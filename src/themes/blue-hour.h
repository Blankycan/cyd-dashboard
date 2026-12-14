#pragma once
// =============================================================================
// CYD Dashboard — color theme: Blue Hour (the deep blue sky just after sunset,
// indigo overhead, a violet haze at the horizon, cool pale-blue light)
//
// Selected via CYD_THEME_BLUE_HOUR in config.h (see theme.h for the dispatch).
//
// Started from afterglow with its warm sunset colours swapped for cool ones.
// Blues are the one family this panel is kind to; the lavender accent carries
// plenty of red so it doesn't drift to plain blue. Warn/alert stay amber/red
// (city lights) so status still stands out. Expect a hardware tuning pass.
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// RAW PALETTE  (24-bit RGB hex)
// -----------------------------------------------------------------------------

#define PAL_GLOW        0xB070FF  // violet haze      — scene horizons
#define PAL_PINK        0xFF3CA0  // neon pink        — the few pink accents (see Level 3)

// --- UI backgrounds ---
#define PAL_BG          0x040818  // deep indigo-navy — main background
#define PAL_PANEL       0x0C1640  // deep indigo      — panel / card background
#define PAL_BORDER      0x3A5CD8  // royal blue       — panel borders
#define PAL_DIVIDER     0x18286A  // dim indigo       — horizontal dividers

// --- Text ---
#define PAL_TEXT_PRI    0xA8C8FF  // ice blue         — primary labels (clock, titles)
#define PAL_TEXT_SEC    0x8C96F0  // periwinkle       — secondary / subtitles
#define PAL_TEXT_DIM    0x5468A8  // slate blue       — timestamps, inactive text

// --- Status / progress ---
#define PAL_OK          0x4A8CFF  // clear blue       — idle, normal, connected
#define PAL_WARN        0xFF8A20  // streetlight amber — usage >70%, mild alert
#define PAL_ALERT       0xFF2A10  // red              — usage >90%, disconnect
#define PAL_BAR_TRACK   0x08102C  // near-black indigo — progress bar background

// -----------------------------------------------------------------------------
// LVGL COLOR MACROS  (use these everywhere in firmware UI code)
// lv_color_hex() accepts 0xRRGGBB and handles RGB565 conversion internally.
// -----------------------------------------------------------------------------
#include <lvgl.h>

#define LVC(hex)            lv_color_hex(hex)

#define COL_BG              LVC(PAL_BG)
#define COL_PANEL           LVC(PAL_PANEL)
#define COL_BORDER          LVC(PAL_BORDER)
#define COL_DIVIDER         LVC(PAL_DIVIDER)

#define COL_TEXT_PRI        LVC(PAL_TEXT_PRI)
#define COL_TEXT_SEC        LVC(PAL_TEXT_SEC)
#define COL_TEXT_DIM        LVC(PAL_TEXT_DIM)

#define COL_OK              LVC(PAL_OK)
#define COL_WARN            LVC(PAL_WARN)
#define COL_ALERT           LVC(PAL_ALERT)
#define COL_BAR_TRACK       LVC(PAL_BAR_TRACK)

#define COL_GLOW            LVC(PAL_GLOW)

// -----------------------------------------------------------------------------
// LEVEL 2 — Per-widget semantic tokens
// Derived from palette; override per-widget appearance without touching PAL_*.
// -----------------------------------------------------------------------------

#define COL_TITLE           LVC(PAL_TEXT_PRI)
#define COL_DIVIDER_INNER   LVC(PAL_DIVIDER)
#define COL_BAR_BG          LVC(PAL_BAR_TRACK)
#define COL_BAR_FILL        LVC(PAL_OK)
#define COL_BAR_WARN        LVC(PAL_WARN)
#define COL_BAR_ALERT       LVC(PAL_ALERT)
#define COL_BAR_INACTIVE    LVC(PAL_TEXT_DIM)
#define COL_BAR_LABEL       LVC(PAL_TEXT_DIM)
#define COL_BAR_VALUE       LVC(PAL_OK)
#define COL_BAR_EXTRA       LVC(PAL_TEXT_DIM)

// -----------------------------------------------------------------------------
// LEVEL 3 — Per-widget overrides specific to Blue Hour
// Topbar sits on the indigo panel with an ice-blue clock. Pink is used
// sparingly as the "something is happening" colour: active dot, now-playing
// icon and song title, the calendar's now marker and Claude's working dots.
// Scene skies go from deep indigo overhead to a violet haze at the horizon.
// -----------------------------------------------------------------------------

#define COL_TOPBAR_BG         LVC(PAL_PANEL)
#define COL_TOPBAR_CLOCK      LVC(PAL_TEXT_PRI)
#define COL_TOPBAR_DATE       LVC(PAL_TEXT_DIM)

#define COL_DOT_ACTIVE        LVC(PAL_PINK)

#define COL_MUSIC_ICON_PLAY   LVC(PAL_PINK)
#define COL_MUSIC_TITLE       LVC(PAL_PINK)

#define COL_CALENDAR_NOW_MARK       LVC(PAL_PINK)
#define COL_CLAUDE_WORK_DOT_ACTIVE  LVC(PAL_PINK)

#define COL_SCENE_SYNTH_SKY_TOP   LVC(PAL_BG)
#define COL_SCENE_SYNTH_SKY_LOW   lv_color_mix(LVC(PAL_GLOW), LVC(PAL_BG), 100)

#define COL_SCENE_LOFI_SKY_TOP    lv_color_mix(LVC(PAL_BORDER), LVC(PAL_BG), 70)
#define COL_SCENE_LOFI_SKY_LOW    lv_color_mix(LVC(PAL_GLOW), LVC(PAL_BG), 90)

// -----------------------------------------------------------------------------
// RGB565 MACROS  (use these for any direct TFT_eSPI drawing outside LVGL)
// -----------------------------------------------------------------------------
#define _R5(hex)  (((hex) >> 19) & 0x1F)
#define _G6(hex)  (((hex) >> 10) & 0x3F)
#define _B5(hex)  (((hex) >>  3) & 0x1F)
#define PAL565(hex) ((_R5(hex) << 11) | (_G6(hex) << 5) | _B5(hex))

#define TFT_COL_BG          PAL565(PAL_BG)
#define TFT_COL_PANEL       PAL565(PAL_PANEL)
#define TFT_COL_TEXT_PRI    PAL565(PAL_TEXT_PRI)
#define TFT_COL_TEXT_SEC    PAL565(PAL_TEXT_SEC)
#define TFT_COL_OK          PAL565(PAL_OK)
#define TFT_COL_WARN        PAL565(PAL_WARN)
#define TFT_COL_ALERT       PAL565(PAL_ALERT)
#define TFT_COL_GLOW        PAL565(PAL_GLOW)
