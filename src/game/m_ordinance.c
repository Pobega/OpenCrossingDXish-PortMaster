#include "m_ordinance.h"

#include "m_common_data.h"
#include "m_npc_schedule.h"

#ifdef TARGET_PC
#include "pc_settings.h"
#endif

#ifdef TARGET_PC
static int s_mOR_live_ordinance = -1;
#endif

extern int mOR_GetOrdinance(void) {
#ifdef TARGET_PC
    if (!g_pc_settings.ordinances_enabled) {
        return PC_ORDINANCE_OFF;
    }
    if (s_mOR_live_ordinance < 0) {
        int ord = g_pc_settings.ordinance;
        if (ord < 0 || ord >= PC_ORDINANCE_COUNT) {
            ord = PC_ORDINANCE_OFF;
        }
        s_mOR_live_ordinance = ord;
    }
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
    mOR_OnOrdinanceChanged();
#else
    (void)ord;
#endif
}

extern void mOR_CommitOrdinance(void) {
#ifdef TARGET_PC
    if (s_mOR_live_ordinance >= 0 && g_pc_settings.ordinance != s_mOR_live_ordinance) {
        g_pc_settings.ordinance = s_mOR_live_ordinance;
        pc_settings_save();
    }
#endif
}

extern void mOR_ReloadOrdinance(void) {
#ifdef TARGET_PC
    s_mOR_live_ordinance = -1;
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
