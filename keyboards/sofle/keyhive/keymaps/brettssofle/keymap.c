/* Copyright 2020 Josef Adamcik
 * Modification for VIA support and RGB underglow by Jens Bonk-Wiltfang
 * Vial / RP2040 / Cirque trackpad port by Brett-D
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "brettssofle.h"
#include "diag.h"
#include "pet.h"
#include "led_fx.h"
#include "user_config.h"
#include "trackpad.h"
#include "oled_pages.h"
#include "config_mode.h"
#include "rgb_driver.h"
#include "perf.h"
#include "display.h"
#include "macros.h"
#include "kb_config.h"

// Default keymap. Everything here can be changed live in Vial.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
 * QWERTY
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | ESC  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Tab  |   A  |   S  |   D  |   F  |   G  |-------.    ,-------|   H  |   J  |   K  |   L  |   ;  |  '   |
 * |------+------+------+------+------+------| Mute  |    |       |------+------+------+------+------+------|
 * |LShift|   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | LGUI | LAlt | LCTR |LOWER | /Space  /       \Enter \  |RAISE | RCTR | RAlt | RGUI |
 *            `-----------------------------------'           '------''---------------------------'
 */
[_QWERTY] = LAYOUT(
   KC_GRV, KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                         KC_6    , KC_7   , KC_8   , KC_9   , KC_0   , KC_GRV ,
   KC_ESC, KC_Q   , KC_W   , KC_E   , KC_R   , KC_T   ,                         KC_Y    , KC_U   , KC_I   , KC_O   , KC_P   , KC_BSPC,
   KC_TAB, KC_A   , KC_S   , KC_D   , KC_F   , KC_G   ,                         KC_H    , KC_J   , KC_K   , KC_L   , KC_SCLN, KC_QUOT,
  KC_LSFT, KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   , KC_MUTE, OLED_PAGE,     KC_N    , KC_M   , KC_COMM, KC_DOT , KC_SLSH, KC_RSFT,
                  KC_LGUI, KC_LALT, KC_LCTL, MO(_LOWER), KC_SPC ,         KC_ENT  , MO(_RAISE), KC_RCTL, KC_RALT, KC_RGUI
),
/*
 * COLEMAK-DH
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | ESC  |   Q  |   W  |   F  |   P  |   B  |                    |   J  |   L  |   U  |   Y  |   ;  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | TAB  |   A  |   R  |   S  |   T  |   G  |-------.    ,-------|   M  |   N  |   E  |   I  |   O  |  '   |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |LShift|   Z  |   X  |   C  |   D  |   V  |-------|    |-------|   K  |   H  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | LGUI | LAlt | LCTR |LOWER | /Enter  /       \Space \  |RAISE | RCTR | RAlt | RGUI |
 *            `-----------------------------------'           '------''---------------------------'
 */
[_COLEMAK] = LAYOUT(
  KC_GRV , KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                          KC_6    , KC_7   , KC_8   , KC_9   , KC_0   , KC_GRV ,
  KC_ESC , KC_Q   , KC_W   , KC_F   , KC_P   , KC_B   ,                          KC_J    , KC_L   , KC_U   , KC_Y   , KC_SCLN, KC_BSPC,
  KC_TAB , KC_A   , KC_R   , KC_S   , KC_T   , KC_G   ,                          KC_M    , KC_N   , KC_E   , KC_I   , KC_O   , KC_QUOT,
  KC_LSFT, KC_Z   , KC_X   , KC_C   , KC_D   , KC_V   , _______, _______,        KC_K    , KC_H   , KC_COMM, KC_DOT , KC_SLSH, KC_RSFT,
                  KC_LGUI, KC_LALT, KC_LCTL, MO(_LOWER), KC_ENT ,         KC_SPC  , MO(_RAISE), KC_RCTL, KC_RALT, KC_RGUI
),
/* LOWER
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F11  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   !  |   @  |   #  |   $  |   %  |-------.    ,-------|   ^  |   &  |   *  |   (  |   )  |   |  |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |  =   |  -   |  +   |   {  |   }  |-------|    |-------|   [  |   ]  |   ;  |   :  |   \  |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 */
[_LOWER] = LAYOUT(
  _______, KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5  ,                         KC_F6  , KC_F7  , KC_F8  , KC_F9  , KC_F10 , KC_F11 ,
  KC_GRV , KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                         KC_6   , KC_7   , KC_8   , KC_9   , KC_0   , KC_F12 ,
  _______, KC_EXLM, KC_AT  , KC_HASH, KC_DLR , KC_PERC,                         KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,
  _______, KC_EQL , KC_MINS, KC_PLUS, KC_LCBR, KC_RCBR, _______,    _______,    KC_LBRC, KC_RBRC, KC_SCLN, KC_COLN, KC_BSLS, _______,
                  _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______
),
/* RAISE
 * ,-----------------------------------------.                    ,-----------------------------------------.
* |Cycle |      |      |      |      |      |                    |      |      |      |      |      |Config|
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ins  | Pscr | Menu |      |      |                    | PgUp |      |  Up  |      |      | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | LAlt | LCtl |LShift|      | Caps |-------.    ,-------| PgDn | Left | Down | Right|  Del | Bspc |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      | Undo |  Cut | Copy | Paste|      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 */
[_RAISE] = LAYOUT(
    CYCLE, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, CONFIG_MODE,
  _______, KC_INS , KC_PSCR, KC_APP , XXXXXXX, XXXXXXX,                         KC_PGUP, _______, KC_UP  , _______, _______, KC_BSPC,
  _______, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX, KC_CAPS,                         KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, KC_DEL , KC_BSPC,
  _______, KC_UNDO, KC_CUT , KC_COPY, KC_PASTE, XXXXXXX, _______,   _______,    XXXXXXX, _______, XXXXXXX, _______, XXXXXXX, _______,
                   _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______
),
/* MOUSE (turns on automatically while the trackpad is touched)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |      |      | Right| Left |                    | Left | Right|      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------.    ,-------|DrgScr| Left | Right|Middle|      |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 * Hold T (or Y) and move the finger to drag.
 */
[_MOUSE] = LAYOUT(
  _______, _______, _______, _______, _______, _______,                         _______    , _______, _______, _______, _______, _______,
  _______, _______, _______, _______, MS_BTN2, MS_BTN1,                         MS_BTN1    , MS_BTN2, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______,                         DRAG_SCROLL, MS_BTN1, MS_BTN2, MS_BTN3, _______, _______,
  _______, _______, _______, _______, _______, _______, _______,    _______,    _______    , _______, _______, _______, _______, _______,
                   _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______
),
/* ADJUST: Lower + Raise held together (any keys mapped to MO(Lower) and
 * MO(Raise) work). Empty (transparent) to start; fill it in Vial or the
 * config page.
 */
[_ADJUST] = LAYOUT(
  _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______,    _______,    _______, _______, _______, _______, _______, _______,
                   _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______
),
};

#ifdef ENCODER_MAP_ENABLE
// Left knob: volume. Right knob: page up/down.
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGDN, KC_PGUP) },
    [_COLEMAK] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_LOWER]   = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_RAISE]   = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_MOUSE]   = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_ADJUST]  = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
};
#endif

// Adjust is on while both Lower and Raise are on, however they were turned on.
layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (builtin_macro_process(keycode, record)) {
        return false; // v28 built-in macros (macros.c)
    }
    switch (keycode) {
        case CYCLE:
            if (record->event.pressed) {
                set_single_persistent_default_layer((get_highest_layer(default_layer_state) + 1) % BASE_LAYERS);
            }
            return false;
        case DRAG_SCROLL:
            trackpad_set_drag_scroll(record->event.pressed);
            return false;
        case CONFIG_MODE:
            if (record->event.pressed) {
                config_mode_toggle();
            }
            return false;
        case WIGGLE:
            if (record->event.pressed) {
                wiggler_toggle();
            }
            return false;
        case OLED_PAGE:
            oled_page_key(record); // next page / pet care menu (page_key.c)
            return false;
    }
    return true;
}

#ifdef RGB_MATRIX_ENABLE
// Turn the LEDs off after the chosen idle time (config mode, LEDs tab)
// without any key, encoder or trackpad activity, and restore the saved state on
// the next input.
static bool idle_off = false;

// v29c: the config page is changing or saving the lighting. If the idle
// timeout had switched the LEDs off, they come back as they are (not from
// EEPROM: that would drop the page's preview), and it counts as activity, so
// a save never stores the idle "off" as the setting.
void rgb_idle_resume(void) {
    set_activity_timestamps(timer_read32(), last_encoder_activity_time(), last_pointing_device_activity_time());
    if (idle_off) {
        rgb_matrix_enable_noeeprom();
        idle_off = false;
    }
}

static void rgb_idle_task(void) {
    uint32_t    timeout  = user_config_rgb_idle_ms();
    bool        idle     = timeout && last_input_activity_elapsed() > timeout;

    if (idle && !idle_off) {
        if (rgb_matrix_is_enabled()) {
            rgb_matrix_disable_noeeprom();
            idle_off = true;
        }
    } else if (!idle && idle_off) {
        rgb_matrix_reload_from_eeprom();
        idle_off = false;
    }
}
#endif

void keyboard_pre_init_user(void) {
    kb_config_migrate(); // v29b: before anything reads the datablock (kb_config.c)
}

void keyboard_post_init_user(void) {
    diag_init(); // a crash record from the previous run (diag.c)
#ifdef OLED_ENABLE
    oled_right_init();
#endif
    user_config_init(); // the EECONFIG_USER settings (press-to-click, LED zones / idle)
    pet_init(); // before the OLED page: a saved pet page needs pet_enabled()
    oled_pages_init();
    display_init();
#ifdef RGB_MATRIX_ENABLE
    led_layers_init();
#endif
    config_mode_init();
    macros_buffer_end_fix(); // v29c (macros.c)
    if (!is_keyboard_master()) {
        diag_watchdog_start(); // v29: a stuck right half restarts by itself (diag.c)
    }
}

// v27 loop profiler (perf.c): the scan is done (left: with the split sync).
void matrix_scan_user(void) {
    perf_mark(PF_SCAN);
}
void matrix_slave_scan_user(void) {
    perf_mark(PF_SCAN);
}

void housekeeping_task_user(void) {
    perf_mark(PF_TASKS); // everything since the scan that isn't timed on its own
    diag_watchdog_feed(); // right half only (started there)
#ifdef OLED_ENABLE
    oled_right_task(); // right half: OLED I2C recovery (oled.c)
#endif
#ifdef RGB_MATRIX_ENABLE
    // RGB state is owned by the master and synced to the right half.
    if (is_keyboard_master()) {
        rgb_idle_task();
    }
    PERF_SPAN(PF_DITHER, rgb_driver_task()); // dither re-sends; dark when off / suspended, on both halves (rgb_driver.c)
#endif
    PERF_SPAN(PF_PET, pet_task());
    PERF_SPAN(PF_SYNC, oled_pages_task());
    wiggler_task();
    PERF_SPAN(PF_NET, config_mode_task());
#ifdef RGB_MATRIX_ENABLE
    PERF_SPAN(PF_SYNC, led_fx_task()); // lighting settings / test ripples to the right half
#endif
    PERF_SPAN(PF_SYNC, display_task()); // OLED display settings + menu to the right half, its loop profile back
    perf_loop_end();
}

#ifdef RGB_MATRIX_ENABLE
// The master's USB suspend loop (no housekeeping there).
void suspend_power_down_user(void) {
    rgb_driver_task();
}
#endif
