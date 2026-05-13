#include QMK_KEYBOARD_H

enum layers {
    _BASE = 0,
    _MOD_LEFT,   // Left home row becomes modifiers (for right-hand letters)
    _MOD_RIGHT,  // Right home row becomes modifiers (for left-hand letters)
    _SYMBOL,
    _NUMBER,
    _NAV,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    // Lily58 LAYOUT macro: 58 keys
    //   Row 0: 6L + 6R = 12
    //   Row 1: 6L + 6R = 12
    //   Row 2: 6L + 6R = 12
    //   Row 3: 6L + 1extraL + 1extraR + 6R = 14
    //   Thumb: 4L + 4R = 8
    //
    // 3x6 design — row 3 entirely KC_NO.
    //
    // This layout has ZERO timing-based keys. Modifiers are accessed via
    // dedicated layers (Mod-Left, Mod-Right) activated by momentary thumb keys.
    //
    // Thumb layout:
    //   Left:  MO(_NAV)  Esc    Space   MO(_MOD_LEFT)
    //   Right: MO(_MOD_RIGHT)  Enter  Bksp  MO(_SYMBOL)
    //
    // Number layer access (layer stacking, no timing):
    //   Hold MO(_MOD_LEFT) → right outermost thumb becomes MO(_NUMBER)
    //   Hold MO(_MOD_RIGHT) → left outermost thumb becomes MO(_NUMBER)

    [_BASE] = LAYOUT(
        KC_EQL,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                            KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_MINS,
        KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                            KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_GRV,  KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                            KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_BSLS,
        KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,      KC_NO,    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
                              MO(_NAV), KC_ESC, KC_SPC, MO(_MOD_LEFT),  MO(_MOD_RIGHT), KC_ENT, KC_BSPC, MO(_SYMBOL)
    ),

    // Mod-Left: hold right inner thumb → left home row = Ctrl/Alt/GUI/Shift
    // Right outermost thumb becomes MO(_NUMBER) for layer stacking
    [_MOD_LEFT] = LAYOUT(
        _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
        _______, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, _______,                        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______,      _______,  _______, _______, _______, _______, _______, _______,
                                   _______, _______, _______, _______,      _______, _______, _______, MO(_NUMBER)
    ),

    // Mod-Right: hold left inner thumb → right home row = Shift/GUI/Alt/Ctrl
    // Left outermost thumb becomes MO(_NUMBER) for layer stacking
    [_MOD_RIGHT] = LAYOUT(
        _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,                         _______, KC_RSFT, KC_RGUI, KC_RALT, KC_RCTL, _______,
        _______, _______, _______, _______, _______, _______,                         _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______,      _______,  _______, _______, _______, _______, _______, _______,
                                MO(_NUMBER), _______, _______, _______,      _______, _______, _______, _______
    ),

    // Symbol layer — hold right outermost thumb MO(_SYMBOL)
    [_SYMBOL] = LAYOUT(
        XXXXXXX, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                       KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, QK_BOOT,
        XXXXXXX, KC_GRV,  KC_TILD, KC_UNDS, KC_MINS, KC_PLUS,                       KC_EQL,  KC_LCBR, KC_RCBR, KC_LBRC, KC_RBRC, XXXXXXX,
        XXXXXXX, KC_BSLS, KC_PIPE, KC_LABK, KC_RABK, KC_QUES,                       KC_SLSH, KC_LPRN, KC_RPRN, KC_SCLN, KC_COLN, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    _______, _______, _______, _______,      _______, _______, _______, _______
    ),

    // Number layer — accessed via layer stacking (hold Mod-Left/Right first, then Number)
    [_NUMBER] = LAYOUT(
        XXXXXXX, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                            KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    XXXXXXX,
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                          KC_ASTR, KC_4,    KC_5,    KC_6,    KC_PLUS, KC_MINS,
        KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,                         KC_0,    KC_1,    KC_2,    KC_3,    KC_DOT,  KC_SLSH,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    _______, _______, _______, _______,      _______, _______, _______, _______
    ),

    // Nav layer — hold left outermost thumb MO(_NAV)
    // Left home row = plain modifiers for chording with right-hand nav
    [_NAV] = LAYOUT(
        QK_BOOT, XXXXXXX, KC_VOLD, KC_MUTE, KC_VOLU, XXXXXXX,                       KC_HOME, KC_PGDN, KC_PGUP, KC_END,  XXXXXXX, QK_BOOT,
        XXXXXXX, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, XXXXXXX,                       KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, KC_MPRV, KC_MPLY, KC_MNXT, XXXXXXX,                       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    _______, _______, _______, _______,      _______, _______, _______, _______
    ),
};
