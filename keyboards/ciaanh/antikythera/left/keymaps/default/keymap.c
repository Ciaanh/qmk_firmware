/* Copyright 2026 Ciaanh (@ciaanh)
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
#include QMK_KEYBOARD_H

enum layers
{
    _BASE,
    _FUNCTION
};

/* Wheel click: play/pause when tapped, function layer when held */
#define WHL_FN LT(_FUNCTION, KC_MPLY)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Keymap: BASE (middle finger on the W / S / X column)
*   ,-----------------------------------------------.
*   |  ESC  |   1   |   2   |   3   |   4   |   5   |
*   |-------+-------+-------+-------+-------+-------|   ,---------.
*   |  Tab  |   Q   |   W   |   E   |   R   |   T   |   | Play/FN |  (wheel: volume)
*   |-------+-------+-------+-------+-------+-------|   `---------'
*   | Shift |   A   |   S   |   D   |   F   |   G   |            |   Up  |
*   |-------+-------+-------+-------+-------+-------|    ,-------+-------+-------.
*   | Ctrl  |   Z   |   X   |   C   |   V   |   B   |    | Left  |  Down | Right |
*   `-----------------------------------------------'    `-------+-------+-------'
*                                                     Thumb: Space
*/
    [_BASE] = LAYOUT(
         KC_ESC,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,
         KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,
        KC_LSFT,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,
        KC_LCTL,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,

                     WHL_FN,
                     KC_SPC,
                      KC_UP,
            KC_LEFT, KC_DOWN, KC_RGHT
    ),

/* Keymap: FUNCTION (hold the wheel click; wheel: LED brightness)
*   ,-----------------------------------------------.
*   | BOOT  |  F1   |  F2   |  F3   |  F4   |  F5   |
*   |-------+-------+-------+-------+-------+-------|
*   | CapsL |  F6   |  F7   |  F8   |  F9   |  F10  |
*   |-------+-------+-------+-------+-------+-------|            | PgUp  |
*   | Shift | LAlt  | LGui  |  F11  |  F12  |  Del  |    ,-------+-------+-------.
*   |-------+-------+-------+-------+-------+-------|    | Home  | PgDn  |  End  |
*   | Ctrl  |RGB tog| Effect|  Hue  |  Sat  | Speed |    `-------+-------+-------'
*   `-----------------------------------------------'   Thumb: Enter
*/
    [_FUNCTION] = LAYOUT(
        QK_BOOT,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,
        KC_CAPS,   KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,
        _______, KC_LALT, KC_LGUI,  KC_F11,  KC_F12,  KC_DEL,
        _______, RM_TOGG, RM_NEXT, RM_HUEU, RM_SATU, RM_SPDU,

                    _______,
                     KC_ENT,
                    KC_PGUP,
            KC_HOME, KC_PGDN, KC_END
    )
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]     = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_FUNCTION] = { ENCODER_CCW_CW(RM_VALD, RM_VALU) }
};
// clang-format on
