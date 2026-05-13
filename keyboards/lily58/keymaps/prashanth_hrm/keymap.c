#include QMK_KEYBOARD_H

enum layers {
    _BASE = 0,
    _SYMBOL,
    _NUMBER,
    _NAV,
};

// Home row mods — CAG order (no Shift on home row; Shift is on thumb)
#define HM_A MT(MOD_LCTL, KC_A)
#define HM_S MT(MOD_LALT, KC_S)
#define HM_D MT(MOD_LGUI, KC_D)
#define HM_K MT(MOD_RGUI, KC_K)
#define HM_L MT(MOD_RALT, KC_L)
#define HM_SCLN MT(MOD_RCTL, KC_SCLN)

const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM =
    LAYOUT(
        'L', 'L', 'L', 'L', 'L', 'L',                      'R', 'R', 'R', 'R', 'R', 'R',
        'L', 'L', 'L', 'L', 'L', 'L',                      'R', 'R', 'R', 'R', 'R', 'R',
        'L', 'L', 'L', 'L', 'L', 'L',                      'R', 'R', 'R', 'R', 'R', 'R',
        'L', 'L', 'L', 'L', 'L', 'L', '*',      '*', 'R', 'R', 'R', 'R', 'R', 'R',
                            '*', '*', '*', '*',      '*', '*', '*', '*'
    );

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    // Lily58 LAYOUT macro: 58 keys
    //   Row 0: 6L + 6R = 12
    //   Row 1: 6L + 6R = 12
    //   Row 2: 6L + 6R = 12
    //   Row 3: 6L + 1extraL + 1extraR + 6R = 14  (extra keys between main grid and thumb)
    //   Thumb: 4L + 4R = 8
    //
    // We use a 3x6 design — the bottom row (row 3) is all KC_NO except the
    // two "extra" keys which are also KC_NO on our build (we don't use them).

    [_BASE] = LAYOUT(
        // Row 0: outer column keys
        KC_EQL,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_MINS,
        // Row 1: home row with CAG mods
        KC_TAB,  HM_A,    HM_S,    HM_D,    KC_F,    KC_G,                        KC_H,    KC_J,    HM_K,    HM_L,    HM_SCLN, KC_QUOT,
        // Row 2: bottom row of our 3x6
        KC_GRV,  KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                        KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_BSLS,
        // Row 3: disabled (3x6 means we don't use this row)
        KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
        // Thumb: Nav, Esc, Space, Symbol | Number, Enter, Shift, Bksp
                              MO(_NAV), KC_ESC, KC_SPC, MO(_SYMBOL),     MO(_NUMBER), KC_ENT, KC_LSFT, KC_BSPC
    ),

    [_SYMBOL] = LAYOUT(
        XXXXXXX, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                     KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, XXXXXXX,
        XXXXXXX, KC_GRV,  KC_TILD, KC_UNDS, KC_MINS, KC_PLUS,                     KC_EQL,  KC_LCBR, KC_RCBR, KC_LBRC, KC_RBRC, XXXXXXX,
        XXXXXXX, KC_BSLS, KC_PIPE, KC_LABK, KC_RABK, KC_QUES,                     KC_SLSH, KC_LPRN, KC_RPRN, KC_SCLN, KC_COLN, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    _______, _______, _______, _______,   _______, _______, _______, _______
    ),

    [_NUMBER] = LAYOUT(
        XXXXXXX, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    QK_BOOT,
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                       KC_ASTR, KC_4,    KC_5,    KC_6,    KC_PLUS, KC_MINS,
        KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,                      KC_0,    KC_1,    KC_2,    KC_3,    KC_DOT,  KC_SLSH,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    _______, _______, _______, _______,   _______, _______, _______, _______
    ),

    [_NAV] = LAYOUT(
        QK_BOOT, XXXXXXX, KC_VOLD, KC_MUTE, KC_VOLU, XXXXXXX,                     KC_HOME, KC_PGDN, KC_PGUP, KC_END,  XXXXXXX, QK_BOOT,
        XXXXXXX, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, XXXXXXX,                     KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, KC_MPRV, KC_MPLY, KC_MNXT, XXXXXXX,                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                    _______, _______, _______, _______,   _______, _______, _______, _______
    ),
};
