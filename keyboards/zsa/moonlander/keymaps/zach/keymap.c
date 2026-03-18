/* Copyright 2020 ZSA Technology Labs, Inc <@zsa>
 * Copyright 2020 Jack Humbert <jack.humb@gmail.com>
 * Copyright 2020 Christopher Courtney, aka Drashna Jael're  (@drashna) <drashna@live.com>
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
#include "version.h"

#include "defaults.h"

enum layers {
    BASE,  // default layer
    SYMB,  // symbols
    MDIA,  // media keys
};

enum custom_keycodes {
    VRSN = SAFE_RANGE,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT(
        KC_EQL,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_LEFT,           KC_RGHT, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_DEL,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    TG(SYMB),         TG(SYMB), KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        KC_BSPC, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_HYPR,           KC_MEH,  KC_H,    KC_J,    KC_K,    KC_L,    LT(MDIA, KC_SCLN), LGUI_T(KC_QUOT),
        KC_LSFT, LCTL_T(KC_Z),KC_X,KC_C,    KC_V,    KC_B,                                KC_N,    KC_M,    KC_COMM, KC_DOT,  RCTL_T(KC_SLSH), KC_RSFT,
    LT(SYMB,KC_GRV),WEBUSB_PAIR,A(KC_LSFT),KC_LEFT, KC_RGHT,  LALT_T(KC_APP),    RCTL_T(KC_ESC),   KC_UP,   KC_DOWN, KC_LBRC, KC_RBRC, MO(SYMB),
                                            KC_SPC,  KC_BSPC, KC_LGUI,           KC_LALT,  KC_TAB,  KC_ENT
    ),

    [SYMB] = LAYOUT(
        VRSN,    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   _______,           _______, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        _______, KC_EXLM, KC_AT,   KC_LCBR, KC_RCBR, KC_PIPE, _______,           _______, KC_UP,   KC_7,    KC_8,    KC_9,    KC_ASTR, KC_F12,
        _______, KC_HASH, KC_DLR,  KC_LPRN, KC_RPRN, KC_GRV,  _______,           _______, KC_DOWN, KC_4,    KC_5,    KC_6,    KC_PLUS, _______,
        _______, KC_PERC, KC_CIRC, KC_LBRC, KC_RBRC, KC_TILD,                             KC_AMPR, KC_1,    KC_2,    KC_3,    KC_BSLS, _______,
        EE_CLR,  _______, _______, _______, _______,          RM_VALU,           RM_TOGG,          _______, KC_DOT,  KC_0,    KC_EQL,  _______,
                                            RM_HUED, RM_VALD, RM_HUEU, TOGGLE_LAYER_COLOR,_______, _______
    ),

    [MDIA] = LAYOUT(
        LED_LEVEL,_______,_______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______, QK_BOOT,
        _______, _______, _______, MS_UP, _______, _______, _______,           _______, _______, _______, _______, _______, _______, _______,
        _______, _______, MS_LEFT, MS_DOWN, MS_RGHT, _______, _______,           _______, _______, _______, _______, _______, _______, KC_MPLY,
        _______, _______, _______, _______, _______, _______,                             _______, _______, KC_MPRV, KC_MNXT, _______, _______,
        _______, _______, _______, KC_BTN1, MS_BTN2,         _______,            _______,          KC_VOLU, KC_VOLD, KC_MUTE, _______, _______,
                                            _______, _______, _______,           _______, _______, _______
    ),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
        case VRSN:
            SEND_STRING (QMK_KEYBOARD "/" QMK_KEYMAP " @ " QMK_VERSION);
            return false;
        }
    }
    return true;
}

// Lighting
#ifdef RGB_MATRIX_ENABLE
enum led {
    // LEFT HALF (top → bottom, left → right)
    LED_0A, LED_1A, LED_2A, LED_3A, LED_4A,
    LED_0B, LED_1B, LED_2B, LED_3B, LED_4B,
    LED_0C, LED_1C, LED_2C, LED_3C, LED_4C,
    LED_0D, LED_1D, LED_2D, LED_3D, LED_4D,
    LED_0E, LED_1E, LED_2E, LED_3E, LED_4E,
    LED_0F, LED_1F, LED_2F, LED_3F,
    LED_0G, LED_1G, LED_2G,

    // LEFT THUMBS
    LED_5A, LED_5B, LED_5C, LED_5D,

    // RIGHT HALF (top → bottom, right → left)
    LED_6G, LED_7G, LED_8G, LED_9G, LED_AG,
    LED_6F, LED_7F, LED_8F, LED_9F, LED_AF,
    LED_6E, LED_7E, LED_8E, LED_9E, LED_AE,
    LED_6D, LED_7D, LED_8D, LED_9D, LED_AD,
    LED_6C, LED_7C, LED_8C, LED_9C, LED_AC,
    LED_6B, LED_7B, LED_8B, LED_9B,
    LED_6A, LED_7A, LED_8A,

    // RIGHT THUMBS
    LED_BG, LED_BF, LED_BE, LED_BD,

    LED_COUNT
};

const uint8_t letter_leds[] = {
    // Left Half
    LED_1B, LED_1C, LED_1D, LED_1E, LED_1F,
    LED_2B, LED_2C, LED_2D, LED_2E, LED_2F,
    LED_3B, LED_3C, LED_3D, LED_3E, LED_3F,

    // Right Half
    LED_7C, LED_7D, LED_7E, LED_7F,
    LED_8C, LED_8D, LED_8E, LED_8F
};
#define LETTER_LED_COUNT sizeof(letter_leds)/sizeof(letter_leds[0])

// Colours
const rgb_t RED        = {255, 0, 0};
const rgb_t ORANGE     = {255, 128, 0};
const rgb_t YELLOW     = {255, 255, 0};
const rgb_t LIME       = {128, 255, 0};
const rgb_t GREEN      = {0, 255, 0};
const rgb_t TEAL       = {0, 255, 128};
const rgb_t CYAN       = {0, 255, 255};
const rgb_t SKYBLUE    = {0, 128, 255};
const rgb_t BLUE       = {0, 0, 255};
const rgb_t INDIGO     = {128, 0, 255};
const rgb_t PURPLE     = {255, 0, 255};
const rgb_t PINK       = {255, 0, 128};
const rgb_t WHITE      = {255, 255, 255};
const rgb_t MAGENTA    = {255, 128, 255};
const rgb_t LAVENDER   = {128, 0, 128};
const rgb_t BROWN      = {128, 64, 0};
const rgb_t MAROON     = {128, 0, 0};
const rgb_t OLIVE      = {128, 128, 0};
const rgb_t AQUA       = {0, 128, 128};
const rgb_t NAVY       = {0, 0, 128};
const rgb_t GREY       = {128, 128, 128};
const rgb_t GOLD       = {255, 215, 0};
const rgb_t SALMON     = {250, 128, 114};
const rgb_t CORAL      = {255, 127, 80};
const rgb_t MINT       = {152, 255, 152};
const rgb_t TEALGREEN  = {0, 128, 64};
const rgb_t ORCHID     = {218, 112, 214};
const rgb_t TAN        = {210, 180, 140};
const rgb_t PEACHPINK  = {255, 218, 185};
const rgb_t SKYMAGENTA = {255, 102, 255};
const rgb_t DARKGREEN  = {0, 128, 0};
const rgb_t DARKBLUE   = {0, 0, 64};
const rgb_t BLOODYRED  = {200, 30, 30};
const rgb_t OFF        = {0, 0, 0};

const rgb_t CANCEL = RED;
const rgb_t LAYER = YELLOW;
const rgb_t MODIFIER = DARKGREEN;
const rgb_t UTILITARY = CORAL;
const rgb_t SPECIALKEY = MINT;
const rgb_t FAMILY = SKYBLUE;

/* Lexique
RED : Cancel
YELLOW : Layers
ORANGE : mid finger
LIME : 4th finger
TEAL : index
LAVENDER : pinky
MINT : special keys (nicer than WHITE)
DARKGREEN : modifiers
CORAL : Utilitary
SKYBLUE : Family of keys (keys that go together for extra readibility)
*/

const rgb_t layer_leds[][LED_COUNT] = {
    /*
    // ===== -1 - Colour Tests =====
    {
        [LED_0A] = RED,
        [LED_1A] = ORANGE,
        [LED_2A] = YELLOW,
        [LED_3A] = LIME,
        [LED_4A] = GREEN,

        [LED_0B] = TEAL,
        [LED_1B] = CYAN,
        [LED_2B] = SKYBLUE,
        [LED_3B] = BLUE,
        [LED_4B] = INDIGO,

        [LED_0C] = PURPLE,
        [LED_1C] = PINK,
        [LED_2C] = WHITE,
        [LED_3C] = MAGENTA,
        [LED_4C] = LAVENDER,

        [LED_0D] = BROWN,
        [LED_1D] = MAROON,
        [LED_2D] = OLIVE,
        [LED_3D] = AQUA,
        [LED_4D] = NAVY,

        [LED_0E] = GREY,
        [LED_1E] = GOLD,
        [LED_2E] = SALMON,
        [LED_3E] = CORAL,
        [LED_4E] = MINT,

        [LED_0F] = TEALGREEN,
        [LED_1F] = ORCHID,
        [LED_2F] = TAN,
        [LED_3F] = PEACHPINK,

        [LED_0G] = SKYMAGENTA,
        [LED_1G] = DARKGREEN,
        [LED_2G] = DARKBLUE,

        // Left thumbs
        [LED_5A] = RED,
        [LED_5B] = ORANGE,
        [LED_5C] = YELLOW,
        [LED_5D] = LIME,

        // Right side top → bottom, right → left
        [LED_6G] = GREEN,
        [LED_7G] = TEAL,
        [LED_8G] = CYAN,
        [LED_9G] = SKYBLUE,
        [LED_AG] = BLUE,

        [LED_6F] = INDIGO,
        [LED_7F] = PURPLE,
        [LED_8F] = PINK,
        [LED_9F] = WHITE,
        [LED_AF] = MAGENTA,

        [LED_6E] = LAVENDER,
        [LED_7E] = BROWN,
        [LED_8E] = MAROON,
        [LED_9E] = OLIVE,
        [LED_AE] = AQUA,

        [LED_6D] = NAVY,
        [LED_7D] = GREY,
        [LED_8D] = GOLD,
        [LED_9D] = SALMON,
        [LED_AD] = CORAL,

        [LED_6C] = MINT,
        [LED_7C] = TEALGREEN,
        [LED_8C] = ORCHID,
        [LED_9C] = TAN,
        [LED_AC] = PEACHPINK,

        [LED_6B] = SKYMAGENTA,
        [LED_7B] = DARKGREEN,
        [LED_8B] = DARKBLUE,
        [LED_9B] = RED,

        [LED_6A] = ORANGE,
        [LED_7A] = YELLOW,
        [LED_8A] = LIME,

        [LED_BG] = GREEN,
        [LED_BF] = TEAL,
        [LED_BE] = CYAN,
        [LED_BD] = SKYBLUE,
    }
    */

    // ===== 0 - Base Layer =====
    {
        [LED_0A] = SPECIALKEY,
        [LED_0B] = UTILITARY,
        [LED_0C] = UTILITARY,
        [LED_0D] = UTILITARY,
        [LED_0E] = UTILITARY,
        [LED_0F] = UTILITARY,
        [LED_0G] = UTILITARY,

        [LED_1A] = SPECIALKEY,
        [LED_1B] = LAVENDER,
        [LED_1C] = LIME,
        [LED_1D] = ORANGE,
        [LED_1E] = TEAL,
        [LED_1F] = TEAL,
        [LED_1G] = BLOODYRED,

        [LED_2A] = MODIFIER,
        [LED_2B] = LAVENDER,
        [LED_2C] = LIME,
        [LED_2D] = ORANGE,
        [LED_2E] = TEAL,
        [LED_2F] = TEAL,
        [LED_2G] = BLOODYRED,

        [LED_3A] = MODIFIER,
        [LED_3B] = LAVENDER,
        [LED_3C] = LIME,
        [LED_3D] = ORANGE,
        [LED_3E] = TEAL,
        [LED_3F] = TEAL,

        [LED_4A] = MODIFIER,
        [LED_4B] = MODIFIER,
        [LED_4C] = BLOODYRED, // Caps Lock
        [LED_4D] = LAYER,
        [LED_4E] = LAYER,

        [LED_5A] = MODIFIER,
        [LED_5B] = TEAL,
        [LED_5C] = LAYER,
        [LED_5D] = LAYER,

        [LED_6A] = LAYER,
        [LED_6B] = UTILITARY,
        [LED_6C] = UTILITARY,
        [LED_6D] = UTILITARY,
        [LED_6E] = UTILITARY,
        [LED_6F] = UTILITARY,
        [LED_6G] = SPECIALKEY,

        [LED_7A] = TEAL,
        [LED_7B] = TEAL,
        [LED_7C] = TEAL,
        [LED_7D] = ORANGE,
        [LED_7E] = LIME,
        [LED_7F] = LAVENDER,
        [LED_7G] = LAVENDER,

        [LED_8A] = TEAL,
        [LED_8B] = SPECIALKEY,
        [LED_8C] = TEAL,
        [LED_8D] = ORANGE,
        [LED_8E] = LIME,
        [LED_8F] = LAVENDER,
        [LED_8G] = LAVENDER,

        [LED_9B] = TEAL,
        [LED_9C] = TEAL,
        [LED_9D] = ORANGE,
        [LED_9E] = LIME,
        [LED_9F] = LAVENDER,
        [LED_9G] = LAVENDER,

        [LED_AC] = UTILITARY,
        [LED_AD] = UTILITARY,
        [LED_AE] = UTILITARY,
        [LED_AF] = UTILITARY,
        [LED_AG] = LAYER,

        [LED_BD] = UTILITARY,
        [LED_BE] = LAYER,
        [LED_BF] = TEAL,
        [LED_BG] = SPECIALKEY,
    },

    // ===== 1 - Qwerty =====
    {
        [LED_0A] = OFF,
        [LED_0B] = OFF,
        [LED_0C] = OFF,
        [LED_0D] = OFF,
        [LED_0E] = OFF,
        [LED_0F] = OFF,
        [LED_0G] = OFF,

        [LED_1A] = OFF,
        [LED_1B] = OFF,
        [LED_1C] = OFF,
        [LED_1D] = OFF,
        [LED_1E] = OFF,
        [LED_1F] = OFF,
        [LED_1G] = OFF,

        [LED_2A] = OFF,
        [LED_2B] = OFF,
        [LED_2C] = OFF,
        [LED_2D] = OFF,
        [LED_2E] = OFF,
        [LED_2F] = OFF,
        [LED_2G] = OFF,

        [LED_3A] = OFF,
        [LED_3B] = OFF,
        [LED_3C] = OFF,
        [LED_3D] = OFF,
        [LED_3E] = OFF,
        [LED_3F] = OFF,

        [LED_4A] = OFF,
        [LED_4B] = OFF,
        [LED_4C] = OFF,
        [LED_4D] = OFF,
        [LED_4E] = OFF,

        [LED_5A] = OFF,
        [LED_5B] = OFF,
        [LED_5C] = OFF,
        [LED_5D] = OFF,

        [LED_6A] = CANCEL,
        [LED_6B] = OFF,
        [LED_6C] = OFF,
        [LED_6D] = OFF,
        [LED_6E] = OFF,
        [LED_6F] = OFF,
        [LED_6G] = OFF,

        [LED_7A] = OFF,
        [LED_7B] = OFF,
        [LED_7C] = OFF,
        [LED_7D] = OFF,
        [LED_7E] = OFF,
        [LED_7F] = OFF,
        [LED_7G] = OFF,

        [LED_8A] = OFF,
        [LED_8B] = OFF,
        [LED_8C] = OFF,
        [LED_8D] = OFF,
        [LED_8E] = OFF,
        [LED_8F] = OFF,
        [LED_8G] = OFF,

        [LED_9B] = OFF,
        [LED_9C] = OFF,
        [LED_9D] = OFF,
        [LED_9E] = OFF,
        [LED_9F] = OFF,
        [LED_9G] = OFF,

        [LED_AC] = OFF,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = OFF,

        [LED_BD] = OFF,
        [LED_BE] = OFF,
        [LED_BF] = OFF,
        [LED_BG] = OFF,
    },

    // ===== 2 - Nav & Fn =====
    {
        [LED_0A] = SPECIALKEY,
        [LED_0B] = UTILITARY,
        [LED_0C] = UTILITARY,
        [LED_0D] = UTILITARY,
        [LED_0E] = UTILITARY,
        [LED_0F] = UTILITARY,
        [LED_0G] = UTILITARY,

        [LED_1A] = MODIFIER,
        [LED_1B] = LAVENDER,
        [LED_1C] = FAMILY,
        [LED_1D] = MINT,
        [LED_1E] = FAMILY,
        [LED_1F] = TEAL,
        [LED_1G] = BLOODYRED,

        [LED_2A] = MODIFIER,
        [LED_2B] = MODIFIER,
        [LED_2C] = MINT,
        [LED_2D] = MINT,
        [LED_2E] = MINT,
        [LED_2F] = TEAL,
        [LED_2G] = BLOODYRED,

        [LED_3A] = MODIFIER,
        [LED_3B] = LAVENDER,
        [LED_3C] = FAMILY,
        [LED_3D] = ORANGE,
        [LED_3E] = FAMILY,
        [LED_3F] = TEAL,

        [LED_4A] = MODIFIER,
        [LED_4B] = MODIFIER,
        [LED_4C] = TEAL,
        [LED_4D] = TEAL,
        [LED_4E] = CANCEL,

        [LED_5A] = MODIFIER,
        [LED_5B] = TEAL,
        [LED_5C] = OFF,
        [LED_5D] = TEAL,

        [LED_6A] = UTILITARY,
        [LED_6B] = UTILITARY,
        [LED_6C] = UTILITARY,
        [LED_6D] = UTILITARY,
        [LED_6E] = UTILITARY,
        [LED_6F] = UTILITARY,
        [LED_6G] = OFF,

        [LED_7A] = OFF,
        [LED_7B] = OFF,
        [LED_7C] = UTILITARY,
        [LED_7D] = UTILITARY,
        [LED_7E] = UTILITARY,
        [LED_7F] = UTILITARY,
        [LED_7G] = OFF,

        [LED_8A] = OFF,
        [LED_8B] = SPECIALKEY,
        [LED_8C] = UTILITARY,
        [LED_8D] = UTILITARY,
        [LED_8E] = UTILITARY,
        [LED_8F] = UTILITARY,
        [LED_8G] = OFF,

        [LED_9B] = OFF,
        [LED_9C] = UTILITARY,
        [LED_9D] = UTILITARY,
        [LED_9E] = UTILITARY,
        [LED_9F] = UTILITARY,
        [LED_9G] = OFF,

        [LED_AC] = OFF,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = OFF,

        [LED_BD] = TEAL,
        [LED_BE] = MODIFIER,
        [LED_BF] = MODIFIER,
        [LED_BG] = SPECIALKEY,
    },

        // ===== 3 - Numbers & Symbols =====
    {
        [LED_0A] = SPECIALKEY,
        [LED_0B] = OFF,
        [LED_0C] = OFF,
        [LED_0D] = OFF,
        [LED_0E] = OFF,
        [LED_0F] = OFF,
        [LED_0G] = OFF,

        [LED_1A] = SPECIALKEY,
        [LED_1B] = LAVENDER,
        [LED_1C] = LIME,
        [LED_1D] = ORANGE,
        [LED_1E] = TEAL,
        [LED_1F] = TEAL,
        [LED_1G] = BLOODYRED,

        [LED_2A] = MODIFIER,
        [LED_2B] = LAVENDER,
        [LED_2C] = LAVENDER,
        [LED_2D] = LAVENDER,
        [LED_2E] = LAVENDER,
        [LED_2F] = LAVENDER,
        [LED_2G] = BLOODYRED,

        [LED_3A] = MODIFIER,
        [LED_3B] = LAVENDER,
        [LED_3C] = LIME,
        [LED_3D] = ORANGE,
        [LED_3E] = TEAL,
        [LED_3F] = TEAL,

        [LED_4A] = MODIFIER,
        [LED_4B] = MODIFIER,
        [LED_4C] = OFF,
        [LED_4D] = OFF,
        [LED_4E] = OFF,

        [LED_5A] = MODIFIER,
        [LED_5B] = TEAL,
        [LED_5C] = FAMILY,
        [LED_5D] = FAMILY,

        [LED_6A] = OFF,
        [LED_6B] = OFF,
        [LED_6C] = OFF,
        [LED_6D] = OFF,
        [LED_6E] = OFF,
        [LED_6F] = OFF,
        [LED_6G] = OFF,

        [LED_7A] = TEAL,
        [LED_7B] = TEAL,
        [LED_7C] = TEAL,
        [LED_7D] = ORANGE,
        [LED_7E] = LIME,
        [LED_7F] = LAVENDER,
        [LED_7G] = FAMILY,

        [LED_8A] = SPECIALKEY,
        [LED_8B] = LAVENDER,
        [LED_8C] = LAVENDER,
        [LED_8D] = LAVENDER,
        [LED_8E] = LAVENDER,
        [LED_8F] = LAVENDER,
        [LED_8G] = FAMILY,

        [LED_9B] = TEAL,
        [LED_9C] = TEAL,
        [LED_9D] = ORANGE,
        [LED_9E] = LIME,
        [LED_9F] = LAVENDER,
        [LED_9G] = LAVENDER,

        [LED_AC] = TEAL,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = UTILITARY,

        [LED_BD] = OFF,
        [LED_BE] = CANCEL,
        [LED_BF] = SPECIALKEY,
        [LED_BG] = SPECIALKEY,
    },

        // ===== 4 - Shortcuts =====
    {
        [LED_0A] = SPECIALKEY,
        [LED_0B] = UTILITARY,
        [LED_0C] = UTILITARY,
        [LED_0D] = UTILITARY,
        [LED_0E] = UTILITARY,
        [LED_0F] = UTILITARY,
        [LED_0G] = UTILITARY,

        [LED_1A] = SPECIALKEY,
        [LED_1B] = LAVENDER,
        [LED_1C] = LIME,
        [LED_1D] = ORANGE,
        [LED_1E] = TEAL,
        [LED_1F] = TEAL,
        [LED_1G] = BLOODYRED,

        [LED_2A] = MODIFIER,
        [LED_2B] = LAVENDER,
        [LED_2C] = LIME,
        [LED_2D] = ORANGE,
        [LED_2E] = TEAL,
        [LED_2F] = TEAL,
        [LED_2G] = BLOODYRED,

        [LED_3A] = MODIFIER,
        [LED_3B] = LAVENDER,
        [LED_3C] = LIME,
        [LED_3D] = ORANGE,
        [LED_3E] = TEAL,
        [LED_3F] = TEAL,

        [LED_4A] = MODIFIER,
        [LED_4B] = OFF,
        [LED_4C] = OFF,
        [LED_4D] = OFF,
        [LED_4E] = OFF,

        [LED_5A] = MODIFIER,
        [LED_5B] = MODIFIER,
        [LED_5C] = CANCEL,
        [LED_5D] = OFF,

        [LED_6A] = UTILITARY,
        [LED_6B] = UTILITARY,
        [LED_6C] = UTILITARY,
        [LED_6D] = UTILITARY,
        [LED_6E] = UTILITARY,
        [LED_6F] = UTILITARY,
        [LED_6G] = CANCEL,

        [LED_7A] = OFF,
        [LED_7B] = TEAL,
        [LED_7C] = TEAL,
        [LED_7D] = ORANGE,
        [LED_7E] = LIME,
        [LED_7F] = LAVENDER,
        [LED_7G] = OFF,

        [LED_8A] = OFF,
        [LED_8B] = TEAL,
        [LED_8C] = TEAL,
        [LED_8D] = ORANGE,
        [LED_8E] = LIME,
        [LED_8F] = LAVENDER,
        [LED_8G] = OFF,

        [LED_9B] = TEAL,
        [LED_9C] = TEAL,
        [LED_9D] = ORANGE,
        [LED_9E] = LIME,
        [LED_9F] = LAVENDER,
        [LED_9G] = OFF,

        [LED_AC] = OFF,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = OFF,

        [LED_BD] = OFF,
        [LED_BE] = OFF,
        [LED_BF] = OFF,
        [LED_BG] = SPECIALKEY,
    },

    // ===== 5 - Windows =====
    {
        [LED_0A] = SPECIALKEY,
        [LED_0B] = OFF,
        [LED_0C] = OFF,
        [LED_0D] = OFF,
        [LED_0E] = OFF,
        [LED_0F] = OFF,
        [LED_0G] = OFF,

        [LED_1A] = OFF,
        [LED_1B] = MINT,
        [LED_1C] = MINT,
        [LED_1D] = MINT,
        [LED_1E] = MINT,
        [LED_1F] = BLOODYRED,
        [LED_1G] = RED,

        [LED_2A] = OFF,
        [LED_2B] = UTILITARY,
        [LED_2C] = UTILITARY,
        [LED_2D] = UTILITARY,
        [LED_2E] = UTILITARY,
        [LED_2F] = UTILITARY,
        [LED_2G] = OFF,

        [LED_3A] = OFF,
        [LED_3B] = UTILITARY,
        [LED_3C] = UTILITARY,
        [LED_3D] = UTILITARY,
        [LED_3E] = UTILITARY,
        [LED_3F] = UTILITARY,

        [LED_4A] = OFF,
        [LED_4B] = OFF,
        [LED_4C] = OFF,
        [LED_4D] = OFF,
        [LED_4E] = OFF,

        [LED_5A] = OFF,
        [LED_5B] = OFF,
        [LED_5C] = OFF,
        [LED_5D] = OFF,

        [LED_6A] = OFF,
        [LED_6B] = OFF,
        [LED_6C] = OFF,
        [LED_6D] = OFF,
        [LED_6E] = OFF,
        [LED_6F] = OFF,
        [LED_6G] = OFF,

        [LED_7A] = OFF,
        [LED_7B] = OFF,
        [LED_7C] = OFF,
        [LED_7D] = OFF,
        [LED_7E] = OFF,
        [LED_7F] = OFF,
        [LED_7G] = OFF,

        [LED_8A] = OFF,
        [LED_8B] = OFF,
        [LED_8C] = OFF,
        [LED_8D] = OFF,
        [LED_8E] = OFF,
        [LED_8F] = OFF,
        [LED_8G] = OFF,

        [LED_9B] = OFF,
        [LED_9C] = OFF,
        [LED_9D] = OFF,
        [LED_9E] = OFF,
        [LED_9F] = OFF,
        [LED_9G] = OFF,

        [LED_AC] = OFF,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = OFF,

        [LED_BD] = OFF,
        [LED_BE] = OFF,
        [LED_BF] = OFF,
        [LED_BG] = OFF,
    },

    // ===== 6 - Music =====
    {
        [LED_0A] = OFF,
        [LED_0B] = OFF,
        [LED_0C] = OFF,
        [LED_0D] = OFF,
        [LED_0E] = OFF,
        [LED_0F] = OFF,
        [LED_0G] = OFF,

        [LED_1A] = OFF,
        [LED_1B] = OFF,
        [LED_1C] = OFF,
        [LED_1D] = LAVENDER,
        [LED_1E] = OFF,
        [LED_1F] = OFF,
        [LED_1G] = OFF,

        [LED_2A] = OFF,
        [LED_2B] = OFF,
        [LED_2C] = TEAL,
        [LED_2D] = LAVENDER,
        [LED_2E] = TEAL,
        [LED_2F] = OFF,
        [LED_2G] = OFF,

        [LED_3A] = OFF,
        [LED_3B] = OFF,
        [LED_3C] = OFF,
        [LED_3D] = BLOODYRED,
        [LED_3E] = OFF,
        [LED_3F] = OFF,

        [LED_4A] = OFF,
        [LED_4B] = OFF,
        [LED_4C] = OFF,
        [LED_4D] = CANCEL,
        [LED_4E] = OFF,

        [LED_5A] = OFF,
        [LED_5B] = OFF,
        [LED_5C] = OFF,
        [LED_5D] = OFF,

        [LED_6A] = OFF,
        [LED_6B] = OFF,
        [LED_6C] = OFF,
        [LED_6D] = OFF,
        [LED_6E] = OFF,
        [LED_6F] = OFF,
        [LED_6G] = OFF,

        [LED_7A] = OFF,
        [LED_7B] = OFF,
        [LED_7C] = OFF,
        [LED_7D] = OFF,
        [LED_7E] = OFF,
        [LED_7F] = OFF,
        [LED_7G] = OFF,

        [LED_8A] = OFF,
        [LED_8B] = OFF,
        [LED_8C] = OFF,
        [LED_8D] = OFF,
        [LED_8E] = OFF,
        [LED_8F] = OFF,
        [LED_8G] = OFF,

        [LED_9B] = OFF,
        [LED_9C] = OFF,
        [LED_9D] = OFF,
        [LED_9E] = OFF,
        [LED_9F] = OFF,
        [LED_9G] = OFF,

        [LED_AC] = OFF,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = OFF,

        [LED_BD] = OFF,
        [LED_BE] = OFF,
        [LED_BF] = OFF,
        [LED_BG] = OFF,
    },
    // ===== 7 - Gaming =====
    {
        [LED_0A] = OFF,
        [LED_0B] = OFF,
        [LED_0C] = OFF,
        [LED_0D] = OFF,
        [LED_0E] = OFF,
        [LED_0F] = OFF,
        [LED_0G] = OFF,

        [LED_1A] = OFF,
        [LED_1B] = OFF,
        [LED_1C] = OFF,
        [LED_1D] = OFF,
        [LED_1E] = OFF,
        [LED_1F] = OFF,
        [LED_1G] = OFF,

        [LED_2A] = OFF,
        [LED_2B] = OFF,
        [LED_2C] = OFF,
        [LED_2D] = OFF,
        [LED_2E] = OFF,
        [LED_2F] = OFF,
        [LED_2G] = OFF,

        [LED_3A] = OFF,
        [LED_3B] = OFF,
        [LED_3C] = OFF,
        [LED_3D] = OFF,
        [LED_3E] = OFF,
        [LED_3F] = OFF,

        [LED_4A] = OFF,
        [LED_4B] = OFF,
        [LED_4C] = OFF,
        [LED_4D] = OFF,
        [LED_4E] = OFF,

        [LED_5A] = OFF,
        [LED_5B] = OFF,
        [LED_5C] = OFF,
        [LED_5D] = OFF,

        [LED_6A] = OFF,
        [LED_6B] = OFF,
        [LED_6C] = OFF,
        [LED_6D] = OFF,
        [LED_6E] = OFF,
        [LED_6F] = OFF,
        [LED_6G] = OFF,

        [LED_7A] = OFF,
        [LED_7B] = OFF,
        [LED_7C] = OFF,
        [LED_7D] = OFF,
        [LED_7E] = OFF,
        [LED_7F] = OFF,
        [LED_7G] = OFF,

        [LED_8A] = OFF,
        [LED_8B] = OFF,
        [LED_8C] = OFF,
        [LED_8D] = OFF,
        [LED_8E] = OFF,
        [LED_8F] = OFF,
        [LED_8G] = OFF,

        [LED_9B] = OFF,
        [LED_9C] = OFF,
        [LED_9D] = OFF,
        [LED_9E] = OFF,
        [LED_9F] = OFF,
        [LED_9G] = OFF,

        [LED_AC] = OFF,
        [LED_AD] = OFF,
        [LED_AE] = OFF,
        [LED_AF] = OFF,
        [LED_AG] = CANCEL,

        [LED_BD] = OFF,
        [LED_BE] = OFF,
        [LED_BF] = OFF,
        [LED_BG] = OFF,
    },
};

bool rgb_matrix_indicators_user(void) {
    uint8_t active_layer = get_highest_layer(layer_state);

    if (active_layer >= ARRAY_SIZE(layer_leds)) {
        return true;
    }

    // rgb_matrix_set_color_all(0, 0, 0); // init EVERYTHING to black

    for (uint8_t i = 0; i < LED_COUNT; i++) {
        rgb_t colour = layer_leds[active_layer][i];
        rgb_matrix_set_color(i, colour.r, colour.g, colour.b);
    }

    return true;
}
#endif
