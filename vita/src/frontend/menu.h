// In-game menu, start screen game select, notices, FPS box, loading bar. Ported from ReST-V vita/src/frontend/menu.h
// (common UI of the Re series of Vita emulators): same layout, controls and features, red theme.
#ifndef RS12_MENU_H
#define RS12_MENU_H

#include <stdint.h>

// ---- settings (ux0:data/resys12/settings.cfg, per-game cfg/<set>.cfg, favorites favorites.cfg; key=value) ----
// Vita buttons that can be picked (cycled with left/right on the Controls page). RS12_KEY_NONE = none
enum {
	RS12_KEY_CROSS, RS12_KEY_CIRCLE, RS12_KEY_SQUARE, RS12_KEY_TRIANGLE,
	RS12_KEY_L, RS12_KEY_R, RS12_KEY_SELECT, RS12_KEY_START,
	RS12_KEY_L2, RS12_KEY_R2, RS12_KEY_L3, RS12_KEY_R3, // (a controller's; settings before them: keyver < 2, None was 8)
	// the sticks' directions (settings before them: keyver < 4, None was 12)
	RS12_KEY_LUP, RS12_KEY_LDOWN, RS12_KEY_LLEFT, RS12_KEY_LRIGHT, RS12_KEY_RUP, RS12_KEY_RDOWN, RS12_KEY_RLEFT, RS12_KEY_RRIGHT,
	// a whole stick, any direction: no single press gives it, so it is only stepped to (settings before: keyver < 5, None was 20)
	RS12_KEY_LANY, RS12_KEY_RANY,
	RS12_KEY_COUNT
};
// their bits among the buttons (bits SCE_CTRL_* and RE_PAD_* leave free; masked out of what a pad reports)
#define RS12_STICK_BITS_L 0x00C60000u
#define RS12_STICK_BITS_R 0xF0000000u
#define RS12_STICK_BITS (RS12_STICK_BITS_L | RS12_STICK_BITS_R)
#define RS12_KEY_EXTRA 3 // keys an action can have besides its first
#define RS12_KEY_NONE RS12_KEY_COUNT
// game inputs to map: buttons 1-6 (System 12 JAMMA), coin, start
enum { RS12_ACT_B1, RS12_ACT_B2, RS12_ACT_B3, RS12_ACT_B4, RS12_ACT_B5, RS12_ACT_B6, RS12_ACT_COIN, RS12_ACT_START, RS12_ACT_COUNT };
#define RS12_GAME_BUTTONS 6
enum { RS12_SDIR_UP, RS12_SDIR_DOWN, RS12_SDIR_LEFT, RS12_SDIR_RIGHT, RS12_SDIR_COUNT };
// what a stick direction presses: nothing, a lever direction (order of RS12_SDIR_*), game buttons 1-6, coin, start
enum { RS12_STGT_NONE, RS12_STGT_UP, RS12_STGT_DOWN, RS12_STGT_LEFT, RS12_STGT_RIGHT, RS12_STGT_B1, RS12_STGT_B6 = RS12_STGT_B1 + 5,
	RS12_STGT_COIN, RS12_STGT_START, RS12_STGT_COUNT };
// gun / wheel / lever games: the analog stick that aims or steers, and how a gun follows it
enum { RS12_AIM_LEFT, RS12_AIM_RIGHT, RS12_AIM_STICK_COUNT };
enum { RS12_AIM_POSITION, RS12_AIM_MOVE, RS12_AIM_MODE_COUNT };
// screen: 4:3, full, integer
enum { RS12_ASPECT_4_3, RS12_ASPECT_FULL, RS12_ASPECT_INT, RS12_ASPECT_COUNT };
enum { RS12_FILTER_SMOOTH, RS12_FILTER_SHARP, RS12_FILTER_COUNT };
// scanlines (kept in the settings file for later; no shader yet, so the Display page does not show them)
enum { RS12_SCAN_OFF, RS12_SCAN_CRT_SOFT, RS12_SCAN_CRT_SHARP, RS12_SCAN_PX2, RS12_SCAN_PX3, RS12_SCAN_PX4, RS12_SCAN_COUNT };
enum { RS12_SCAN_LIGHT, RS12_SCAN_MEDIUM, RS12_SCAN_HEAVY, RS12_SCAN_STRENGTH_COUNT };
// outside the game screen (4:3 / integer): black, artwork (ux0:data/resys12/artwork/<set>.png, else the moving corridor),
// solid colour
enum { RS12_BORDER_BLACK, RS12_BORDER_ARTWORK, RS12_BORDER_COLOR, RS12_BORDER_COUNT };
// screen rotation: Auto = vertical games upright on the landscape screen; Vertical L / R = upright with the Vita turned
// left (right edge up) / right (left edge up), directions turned with it
enum { RS12_ROT_AUTO, RS12_ROT_OFF, RS12_ROT_VL, RS12_ROT_VR, RS12_ROT_COUNT };
enum { RS12_BCOL_NAVY, RS12_BCOL_GRAY, RS12_BCOL_MAROON, RS12_BCOL_GREEN, RS12_BCOL_PURPLE, RS12_BCOL_BRICK, RS12_BCOL_COUNT };
// colour theme of the menus (global; Red is the ReSys12 default, Blue the ReST-V one)
enum { RS12_THEME_RED, RS12_THEME_BLUE, RS12_THEME_GREEN, RS12_THEME_PURPLE, RS12_THEME_ORANGE, RS12_THEME_GRAPHITE, RS12_THEME_COUNT };
// display latency: Normal = frames queued for the display (smooth); Low = each frame shown at the next vblank while frames
// are on time (~17 ms sooner), a late one falls back to the queue and the low mode comes back after 10 s (a repeat each)
enum { RS12_LATENCY_NORMAL, RS12_LATENCY_LOW, RS12_LATENCY_COUNT };
// menu confirm button (the other one is back)
enum { RS12_CONFIRM_CROSS, RS12_CONFIRM_CIRCLE, RS12_CONFIRM_COUNT };
// game list filter (SELECT cycles in this order)
enum { RS12_LIST_PLAYABLE, RS12_LIST_ALL, RS12_LIST_FAVORITES, RS12_LIST_FILTER_COUNT };
enum { RS12_TURBO_FAST, RS12_TURBO_MEDIUM, RS12_TURBO_SLOW, RS12_TURBO_SPEED_COUNT };
// combo keys (as in Tekken 6): a Vita button (Square, Triangle, Cross, Circle, L, R) can act as two other Vita buttons
// pressed together. RS12_COMBO_KEYS = keys RS12_KEY_CROSS..RS12_KEY_R
#define RS12_COMBO_KEYS 6
// keys that can be combo keys: those six, then a controller's L2 / R2 / L3 / R3 (the pairs stay of the six)
#define RS12_COMBO_SRC 10
#define RS12_PROFILES 13 // re_pad's RE_PAD_PROFILES: the keys belong to a device (Vita, each kind of controller)
#define RS12_PORTS 2 // players with their own controls (Port 1 = 1P, Port 2 = 2P)

// one player's controls (Controls > Port N Controls; RetroArch style)
typedef struct {
	int keymap[RS12_ACT_COUNT]; // RS12_KEY_* (buttons 2-6 may be RS12_KEY_NONE)
	int keyx[RS12_ACT_COUNT][RS12_KEY_EXTRA]; // more keys for the same action, from the first; RS12_KEY_NONE: no more
	int smap[2][RS12_SDIR_COUNT]; // RS12_STGT_*: what each direction of the left (0) and right (1) stick presses
	int turbo_key;     // Vita button that triggers turbo, RS12_KEY_NONE = off
	int turbo_btn;     // game button to turbo, 1..6
	int turbo_speed;   // RS12_TURBO_*
	int combo[RS12_KEY_COUNT]; // per Vita key: 0 = normal, else the two keys it presses (bit = RS12_KEY_*)
} rs12_port;

typedef struct {
	int fps;           // FPS display
	int aspect;        // RS12_ASPECT_*
	int filter;        // RS12_FILTER_*
	int scan_type;     // RS12_SCAN_* (not applied yet)
	int scan_strength; // RS12_SCAN_LIGHT..HEAVY (not applied yet)
	int border;        // RS12_BORDER_*
	int border_color;  // RS12_BCOL_*
	int rotate;        // RS12_ROT_*
	rs12_port port[RS12_PROFILES]; // controls profiles: one per device (re_pad_profile), not per player
	int pad_src[RS12_PORTS]; // RE_PAD_SRC_* of each player's controller (global only)
	int input_engine;  // RE_PAD_ENGINE_* (global only): Native or the bundled RePad plugin
	int aim_stick;     // RS12_AIM_LEFT / RIGHT: the stick that aims a gun
	int aim_mode;      // RS12_AIM_POSITION (stick position = screen position) / MOVE (stick moves the aim)
	int gun_sens;      // gun aim sensitivity 1..10 (10 = direct)
	int crosshair;     // show the gun aim
	int wheel_stick;   // RS12_AIM_LEFT / RIGHT: the stick that steers (the d-pad steers too)
	int lever_stick;   // RS12_AIM_LEFT / RIGHT: the stick that moves a lever (the d-pad moves it too)
	int gun_fire;      // RS12_KEY_*: gun trigger (also the game's own button mapping), None = off
	int gun_sensor;    // RS12_KEY_*: golgo13 scope sensor
	int gas_key;       // RS12_KEY_*: wheel games' gas pedal
	int brake_key;     // RS12_KEY_*: wheel games' brake pedal
	int touch_keys;    // the touch screen key areas press their keys
	int touch_show;    // the key areas are drawn over the game
	int touch_gun;     // gun games: the touch point aims and fires (the key areas are off then); else the analog stick
	int confirm;      // RS12_CONFIRM_*
	int theme;         // RS12_THEME_* (global only)
	int latency;       // RS12_LATENCY_* (global only): display pacing
	int list_filter;   // RS12_LIST_*
} rs12_settings;
extern rs12_settings g_set;
// game direction = screen direction turned back by this (0, 90, 270 degrees clockwise); set by rs12_settings_apply_video
extern int rs12_input_rot;
// test mode: the board's service DIP switch is on (menu "Test mode (DIP switch)" switches it on/off; not saved)
extern int rs12_dip_service;

// frames per turbo period (press + release): Fast 4, Medium 6, Slow 8
static inline int rs12_turbo_period(int speed) { return speed == 0 ? 4 : speed == 1 ? 6 : 8; }
void rs12_settings_defaults(void);
void rs12_settings_default_keys(void);     // every port and the gun / wheel / touch controls
void rs12_settings_default_port(int port); // one port's buttons, stick, turbo and combo keys
void rs12_settings_load(void);
void rs12_settings_save(void);
uint32_t rs12_act_bits(const rs12_port *p, int act); // the bits of all an action's keys
uint32_t rs12_stick_bits(int lx, int ly, int rx, int ry); // the directions tilted more than 48 from center 128
uint32_t rs12_menu_accent(void);      // the theme's accent colour (ABGR)
uint32_t rs12_key_code(int key);       // RS12_KEY_* -> SCE_CTRL_* (0 for RS12_KEY_NONE)
const char *rs12_key_name(int key);    // "Cross" ... "None"
// per-game settings (cfg/<set>.cfg). If present, rs12_settings_load_game overrides the global values.
// While active, rs12_settings_save writes those items only to the game file and keeps global values in the global file
void rs12_settings_load_game(const char *set);
int rs12_settings_has_game(void);
int rs12_settings_save_game(void);     // current values as this game's settings (1 on success)
int rs12_settings_delete_game(void);   // delete game settings and fall back to global (1 on success)
void rs12_settings_use_global(void);   // game list options: drop game settings and edit global values only
// favorites (favorites.cfg, one set name per line)
int rs12_fav_is(const char *set);
void rs12_fav_toggle(const char *set);
// apply current settings to video output (screen, rotation, filter, border)
void rs12_settings_apply_video(void);

typedef enum {
	RS12_MENU_STAY,
	RS12_MENU_CLOSE,
	RS12_MENU_RESET,
	RS12_MENU_SAVE,        // save to current slot (menu stays open)
	RS12_MENU_LOAD,        // load current slot, then close
	RS12_MENU_SELECT_GAME, // relaunch the app to game select
	RS12_MENU_REFRESH,     // game list options: read the ROM folder again
	RS12_MENU_EXIT,
} rs12_menu_result;

void rs12_menu_init(const char *set, const char *title, int buttons); // after the game is known (buttons = game buttons 2..6)
int rs12_menu_buttons(void); // button count of the current game
int rs12_game_buttons(const char *set); // button count used for a set (from its MAME input port type)
// kernel helper for the PS button and the update install (module/rs12_kctrl.skprx; may restart the app once after boot:
// restarted = the app was started again for it, argument "kctrl")
void rs12_kctrl_init(int restarted);
void rs12_kctrl_cpu3(int hook); // CPU3 for the app's threads (see rs12_cpu3_usable)
void rs12_kctrl_cpu3_release(void);
int rs12_kctrl_ready(void);
int rs12_menu_should_open(uint32_t buttons);              // 1 at the moment SELECT+START or PS is pressed
rs12_menu_result rs12_menu_update(uint32_t buttons);
void rs12_menu_draw(void);  // redraws only when changed
void rs12_menu_hide(void);
int rs12_menu_slot(void);
void rs12_menu_set_game(const char *set);   // the running set (its save state slots)
void rs12_menu_states_changed(void);        // a state was saved: read the slots again

// loading screen: the app's background, game name, stage, moving bar (0-1000)
void rs12_loading_title(const char *title);
void rs12_ps_release(void);               // before exit / relaunch: the PS button back to the system
void rs12_loading_set(int permille);      // any thread: the loader's progress (drawn by rs12_loading_frame)
void rs12_loading_frame(void);            // main thread: draw one frame of the loading screen (waits for vblank)
void rs12_loading_progress(int permille); // set and draw at once
void rs12_loading_done(void);

void rs12_osd_show(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void rs12_osd_tick(void);                   // every frame (hides after 2 s)
void rs12_fps_update(float fps, unsigned frame); // every frame (display refreshed every 0.1 s)
void rs12_fps_hide(void); // while the menu is open
// touch: the gun of the running game follows the touch point (Touch gun on in a gun game); then the key areas are off
int rs12_touch_gun_on(void);
// every frame in a game: the touch key areas drawn over it (redrawn only when the layout or the settings change).
// hidden = 1 while the menu is open
void rs12_touch_overlay_update(int hidden);

// test (ux0:data/resys12/menutest): draw each menu page, notice and FPS box to ux0:data/resys12/menu_<name>.ppm
// (canvas only) and screen_<name>.ppm (whole screen read back from the GPU)
void rs12_menu_selftest(void);

// Start screen game select: tabs by support tier, SELECT filter (Playable/All/Favorites), Square favorite, START (or PS)
// options (Display, Controls, Refresh ROM list), Triangle About; a newer release is offered once (Update / Close / Skip).
// The cursor starts on the last game. Returns the picked set name, or NULL when *quit becomes set (exit request) or Exit is chosen in the options
const char *rs12_game_select(const char *initial_set, const char *rom_dir, volatile int *quit);

#endif
