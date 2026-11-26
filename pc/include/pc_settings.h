#ifndef PC_SETTINGS_H
#define PC_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PC_CATCH_ALERT_OFF = 0,
    PC_CATCH_ALERT_JOURNAL = 1,
    PC_CATCH_ALERT_MUSEUM = 2,
    PC_CATCH_ALERT_BOTH = 3,
    PC_CATCH_ALERT_COUNT = 4,
} PCCatchAlert;

typedef enum {
    PC_FOSSIL_ID_OFF = 0,
    PC_FOSSIL_ID_15 = 1,
    PC_FOSSIL_ID_ALWAYS = 2,
    PC_FOSSIL_ID_COUNT = 3,
} PCFossilIdMode;

typedef enum {
    PC_ORDINANCE_OFF = 0,
    PC_ORDINANCE_EARLY_BIRD = 1,
    PC_ORDINANCE_NIGHT_OWL = 2,
    PC_ORDINANCE_BELL_BOOM = 3,
    PC_ORDINANCE_BEAUTIFUL = 4,
    PC_ORDINANCE_COUNT = 5,
} PCOrdinance;

typedef enum {
    PC_ASPECT_AUTO = 0,
    PC_ASPECT_4_3 = 1,
    PC_ASPECT_3_2 = 2,
    PC_ASPECT_16_9 = 3,
    PC_ASPECT_COUNT = 4,
} PCAspectMode;

typedef struct {
    int window_width;
    int window_height;
    int fullscreen;       /* 0=windowed, 1=fullscreen, 2=borderless */
    int vsync;            /* 0=off, 1=on */
    int msaa;             /* 0=off, 2/4/8=samples */
    int aspect_ratio;     /* PCAspectMode: 0=auto, 1=4:3, 2=3:2, 3=16:9 */
    int preload_textures; /* 0=off (load on demand), 1=on (load all at startup), 2=on + cache file */
    int frameskip;        /* legacy: mapped to fps_target on load */
    int verbose;          /* 0=off, 1=on */
    int show_fps;         /* 0=off, 1=on */
    int master_volume;    /* 0-100 */
    int bgm_volume;       /* 0-100 */
    int sfx_volume;       /* 0-100 */
    int voice_volume;     /* 0-100 */
    int zoom_enabled;     /* 0=off, 1=on */
    int fps_target;       /* 0=60fps, 1=50fps, 2=40fps, 3=30fps, 4=20fps, 5=unlimited, 6=dynamic */
    int render_scale;     /* render resolution %: 100, 75, 50, 25 */
    int window_size;      /* 0=320x240, 1=480x360, 2=640x480, 3=960x720, 4=1280x960, 5=custom */
    int scale_mode;       /* 0=stretch, 1=center (letterbox) */
    int dpad_as_stick;    /* 0=off, 1=on, 2=auto — dpad directions also drive main stick (auto: on when controller has no analog stick) */
    int left_deadzone;    /* left stick deadzone 0-50 (percent of axis range) */
    int right_deadzone;   /* right stick deadzone 0-50 (percent of axis range) */
    int swap_ab_xy;       /* 0=off, 1=on — swap A↔B and X↔Y on the hardcoded gamepad path */
    /* Performance (ARM64 low-spec) — all hot-toggled at runtime, no restart needed */
    int frustum_cull;              /* 0=off, 1=on — PC uses horizontal distance from player, not GPU frustum */
    int frustum_cull_z_margin;     /* extra world units added to each actor's draw range; higher = less culling */
    int frustum_cull_max_distance; /* 0=no cap, else max XZ draw distance (world units); lower = more culling */
    int shadow_quality;         /* 0=all actors+world decals, 1=player only, 2=off (no shadows), 3=player+NPC */
    int reduce_acre_draw;       /* 0=full (up to 4 adjacent), 1=cross (orthogonal only), 2=current acre only */
    int particle_quality;       /* 0=off, 1=25%, 2=50%, 3=75%, 4=full */
    int disable_resetti;  /* 0=normal (Resetti appears on reset), 1=disable reset penalty */
    int bells_to_wallet;  /* 1 = picked-up bell bags go straight to the wallet when they fit */
    int merge_bells;      /* 1 = consolidate Bell bags in pockets when wallet cannot absorb them */
    int skip_boat_song;   /* 1 = hold B during Kapp'n's boat song to skip to the wharf */
    int shop_catalog_tag; /* 1 = show an "In Catalog" badge when inspecting cataloged shop items */
    int catch_alert;      /* PCCatchAlert: 0=off, 1=journal, 2=museum, 3=both */
    int instant_fossil_id;/* PCFossilIdMode: 0=off, 1=after 15 donations, 2=always */
    int batch_donate;     /* 1 = allow marking multiple items in Blathers' donation pocket menu */
    int ordinances_enabled;/* 1 = Post Office terminal can enact Town Ordinances */
    int ordinance;        /* PCOrdinance: 0=off, 1=early bird, 2=night owl, 3=bell boom, 4=beautiful */
    int shop_no_visitor;  /* 1 = Nook's can reach Nookington's without a visitor from another town */
    int borderless_acres; /* endless acres: 0=original acre-by-acre camera, 1=continuous (default) */
    int nes_aspect;       /* NES emulator aspect: 0=fullscreen stretch, 1=4:3 pillarbox (default) */
} PCSettings;

/* Accessor for TUs that can't include pc_settings.h */
int pc_settings_get_nes_aspect(void);
void pc_settings_apply_borderless_acres(void);

extern PCSettings g_pc_settings;

/* Effective XZ cull radius when frustum_cull is on: min(cull_distance+cull_radius+margin, max) or uncapped max */
float pc_settings_cull_limit_xz(float cull_distance, float cull_radius);

void pc_settings_load(void);
void pc_settings_save(void);
void pc_settings_apply(void);
/* After SDL video init, before window creation: if settings.ini did not set
 * a resolution, adopt the display's native mode. */
void pc_settings_autodetect_resolution(void);
void pc_settings_reset_controllers(void);

#ifdef __cplusplus
}
#endif

#endif /* PC_SETTINGS_H */
