#include "m_ordinance.h"

#include "m_common_data.h"
#include "m_npc_schedule.h"

#ifdef TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "m_land.h"
#include "pc_settings.h"
#endif

#ifdef TARGET_PC
static int s_mOR_live_ordinance = PC_ORDINANCE_OFF;
static u16 s_mOR_loaded_land_id = 0;
static int s_mOR_loaded_foreign = -1;
static int s_mOR_dirty = FALSE;

static const char* mOR_GetCurrentCardDir(void) {
    return mLd_PlayerManKindCheck() ? "save/card_b" : "save/card_a";
}

static void mOR_TrimEnd(char* s) {
    int len = (int)strlen(s);

    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' ||
                       s[len - 1] == '\r' || s[len - 1] == '\n')) {
        s[--len] = '\0';
    }
}

static const char* mOR_SkipWs(const char* s) {
    while (*s == ' ' || *s == '\t') {
        s++;
    }
    return s;
}

static int mOR_LoadSidecar(const char* card_dir, u16 expected_land_id) {
    char path[256];
    char line[128];
    FILE* f;
    u16 file_land_id = 0;
    int ord = PC_ORDINANCE_OFF;

    if (card_dir == NULL || strlen(card_dir) + sizeof("/ordinance.ini") > sizeof(path)) {
        return PC_ORDINANCE_OFF;
    }

    sprintf(path, "%s/ordinance.ini", card_dir);
    f = fopen(path, "r");
    if (f == NULL) {
        return PC_ORDINANCE_OFF;
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        const char* p = mOR_SkipWs(line);
        char* eq;
        char* key;
        const char* val;

        if (*p == '#' || *p == ';' || *p == '\0' || *p == '\r' || *p == '\n') {
            continue;
        }

        eq = strchr((char*)p, '=');
        if (eq == NULL) {
            continue;
        }

        *eq = '\0';
        key = (char*)p;
        mOR_TrimEnd(key);

        val = mOR_SkipWs(eq + 1);
        mOR_TrimEnd((char*)val);

        if (strcmp(key, "land_id") == 0) {
            file_land_id = (u16)strtoul(val, NULL, 0);
        } else if (strcmp(key, "ordinance") == 0) {
            ord = atoi(val);
        }
    }

    fclose(f);

    if (file_land_id != 0 && file_land_id == expected_land_id && ord >= 0 && ord < PC_ORDINANCE_COUNT) {
        return ord;
    }
    return PC_ORDINANCE_OFF;
}

static void mOR_EnsureLoaded(void) {
    u16 cur_id = Save_Get(land_info).id;
    int cur_foreign = mLd_PlayerManKindCheck() ? 1 : 0;

    if (cur_id == 0) {
        return;
    }

    if (s_mOR_loaded_land_id != cur_id || s_mOR_loaded_foreign != cur_foreign) {
        s_mOR_live_ordinance = mOR_LoadSidecar(mOR_GetCurrentCardDir(), cur_id);
        s_mOR_loaded_land_id = cur_id;
        s_mOR_loaded_foreign = cur_foreign;
        s_mOR_dirty = FALSE;
    }
}
#endif

extern int mOR_GetOrdinance(void) {
#ifdef TARGET_PC
    if (!g_pc_settings.ordinances_enabled || Save_Get(land_info).id == 0) {
        return PC_ORDINANCE_OFF;
    }
    mOR_EnsureLoaded();
    return s_mOR_live_ordinance;
#else
    return 0;
#endif
}

extern const char* mOR_GetOrdinanceName(int ord) {
#ifdef TARGET_PC
    static const char* const names[PC_ORDINANCE_COUNT] = {
        "None",
        "Early Bird",
        "Night Owl",
        "Bell Boom",
        "Beautiful",
    };

    if (ord < 0 || ord >= PC_ORDINANCE_COUNT) {
        return names[PC_ORDINANCE_OFF];
    }
    return names[ord];
#else
    (void)ord;
    return "None";
#endif
}

extern void mOR_SetOrdinance(int ord) {
#ifdef TARGET_PC
    if (ord < 0 || ord >= PC_ORDINANCE_COUNT) {
        ord = PC_ORDINANCE_OFF;
    }
    s_mOR_live_ordinance = ord;
    s_mOR_loaded_land_id = Save_Get(land_info).id;
    s_mOR_loaded_foreign = mLd_PlayerManKindCheck() ? 1 : 0;
    s_mOR_dirty = TRUE;
    mOR_OnOrdinanceChanged();
#else
    (void)ord;
#endif
}

extern void mOR_CommitOrdinance(const char* card_dir) {
#ifdef TARGET_PC
    u16 cur_id = Save_Get(land_info).id;
    char tmp_path[256];
    char dst_path[256];
    FILE* f;

    if (!s_mOR_dirty || card_dir == NULL || cur_id == 0) {
        return;
    }

    if (strlen(card_dir) + sizeof("/ordinance.ini.tmp") > sizeof(tmp_path)) {
        return;
    }

    sprintf(tmp_path, "%s/ordinance.ini.tmp", card_dir);
    sprintf(dst_path, "%s/ordinance.ini", card_dir);

    f = fopen(tmp_path, "w");
    if (f == NULL) {
        return;
    }

    fprintf(f,
            "# Per-town Animal Crossing ordinance (matched by town land_id)\n"
            "land_id = 0x%04X\n"
            "ordinance = %d\n",
            (unsigned int)cur_id, s_mOR_live_ordinance);

    if (fclose(f) != 0) {
        remove(tmp_path);
        return;
    }

    remove(dst_path);
    if (rename(tmp_path, dst_path) != 0) {
        remove(tmp_path);
        return;
    }

    s_mOR_dirty = FALSE;
#else
    (void)card_dir;
#endif
}

extern void mOR_ReloadOrdinance(void) {
#ifdef TARGET_PC
    s_mOR_loaded_land_id = 0;
    s_mOR_loaded_foreign = -1;
    s_mOR_live_ordinance = PC_ORDINANCE_OFF;
    s_mOR_dirty = FALSE;
#endif
}

extern int mOR_GetTimeShift(void) {
#ifdef TARGET_PC
    switch (mOR_GetOrdinance()) {
        case PC_ORDINANCE_EARLY_BIRD:
            return -mOR_TIME_SHIFT_HOURS;
        case PC_ORDINANCE_NIGHT_OWL:
            return mOR_TIME_SHIFT_HOURS;
        default:
            return 0;
    }
#else
    return 0;
#endif
}

extern int mOR_IsBellBoom(void) {
#ifdef TARGET_PC
    return mOR_GetOrdinance() == PC_ORDINANCE_BELL_BOOM;
#else
    return FALSE;
#endif
}

extern int mOR_IsBeautifulTown(void) {
#ifdef TARGET_PC
    return mOR_GetOrdinance() == PC_ORDINANCE_BEAUTIFUL;
#else
    return FALSE;
#endif
}

extern void mOR_OnOrdinanceChanged(void) {
#ifdef TARGET_PC
    if (Common_Get(clip).npc_clip != NULL) {
        mNPS_set_all_schedule_area();
    }
#endif
}
