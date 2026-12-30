#include QMK_KEYBOARD_H

// Layer enum. _MAC = 0, _LOWER = 1, etc.
enum ashtwin_layers {
    _MAC,
    _LOWER,
    _RAISE,
    _ADJUST,
};

// Custom keycodes. The order must match `customKeycodes` in vial.json.
enum custom_keycodes {
    GRD_SOLID = QK_KB_0,
    GRD_SPLSH,
    GRD_REACT,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // RGB effect shortcut: `gradient_left_right` (static gradient)
        case GRD_SOLID:
            if (record->event.pressed) {
                rgb_matrix_mode(RGB_MATRIX_GRADIENT_LEFT_RIGHT);
            }
            return false;
        // RGB effect shortcut: `splash` (reactive 'splashes')
        case GRD_SPLSH:
            if (record->event.pressed) {
                rgb_matrix_mode(RGB_MATRIX_SPLASH);
            }
            return false;
        // RGB effect shortcut: `solid_reactive_multinexus` (reactive 'pulses')
        case GRD_REACT:
            if (record->event.pressed) {
                rgb_matrix_mode(RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS);
            }
            return false;
        default:
            return true;
    }
}

// The effect to go back to after _RAISE. RGB_MATRIX_NONE when _RAISE isn't the top layer.
static uint8_t original_effect = RGB_MATRIX_NONE;

// Shows `raise_effect` (rgb_matrix_user.inc) while _RAISE is the top layer. Uses the _noeeprom calls so
// that losing power on _RAISE can't leave it saved as the normal effect.
layer_state_t layer_state_set_user(layer_state_t state) {
    if (get_highest_layer(state) == _RAISE) {
        if (original_effect == RGB_MATRIX_NONE) {
            original_effect = rgb_matrix_get_mode();
        }
        rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_raise_effect);
    } else if (original_effect != RGB_MATRIX_NONE) {
        rgb_matrix_mode_noeeprom(original_effect);
        original_effect = RGB_MATRIX_NONE;
    }
    return state;
}

// The Keymap
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Base Mac Layout
    // Right Shift taps Enter, right Ctrl taps Caps Lock. Raise is momentary; TAPPING_TOGGLE taps lock it.
    // ,-----------------------------------------.                   ,-----------------------------------------. ,--------------------.
    // |  `   |  1   |  2   |  3   |  4   |  5   |                   |  6   |  7   |  8   |  9   |  0   |  -   | |  Ins | Home | PgUp |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------| |------+------+------|
    // | Esc  |  Q   |  W   |  E   |  R   |  T   |                   |  Y   |  U   |  I   |  O   |  P   | BSPC | |  Del | End  | PgDn |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------| '--------------------'
    // | Tab  |  A   |  S   |  D   |  F   |  G   |                   |  H   |  J   |  K   |  L   |  ;   |  '   |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------|        ,------.
    // | Shift|  Z   |  X   |  C   |  V   |  B   |                   |  N   |  M   |  ,   |  .   |  /   |Sh/Ent|        | Up   |
    // `-------------+------+------+------+------| ,------. ,------. |------+------+------+------+------+------' ,------+------+------.
    //        | Ctrl | Alt  | Cmd  | Lower| Enter| | Mute | | Play | | Space| Raise| Cmd  | Alt  |Ct/Cap|        | Left | Down | Right|
    //        `----------------------------------' `------' `------' '----------------------------------'        '--------------------'
    //
    [_MAC] = LAYOUT(
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,       KC_5,                     KC_6,   KC_7,       KC_8,    KC_9,    KC_0,    KC_MINS, KC_INS,  KC_HOME, KC_PGUP,
        KC_ESC,  KC_Q,    KC_W,    KC_E,    KC_R,       KC_T,                     KC_Y,   KC_U,       KC_I,    KC_O,    KC_P,    KC_BSPC, KC_DEL,  KC_END,  KC_PGDN,
        KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,       KC_G,                     KC_H,   KC_J,       KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_UP,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,       KC_B,                     KC_N,   KC_M,       KC_COMM, KC_DOT,  KC_SLSH, RSFT_T(KC_ENT), KC_LEFT, KC_DOWN, KC_RIGHT,
                 KC_LCTL, KC_LALT, KC_LGUI, MO(_LOWER), KC_ENT, KC_MUTE, KC_MPLY, KC_SPC, TT(_RAISE), KC_RGUI, KC_RALT, RCTL_T(KC_CAPS)
    ),
    // Lower Layout
    // ,-----------------------------------------.                    ,-----------------------------------------. ,--------------------.
    // |      |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  |  F10 |  =   | |  F11 |Cmd+Lt|      |
    // |------+------+------+------+------+------|                    |------+------+------+------+------+------| |------+------+------|
    // |      |  1   |  2   |  3   |  4   |  5   |                    |  6   |  7   |  8   |  9   |  [   |  ]   | |  F12 |Cmd+Rt|      |
    // |------+------+------+------+------+------|                    |------+------+------+------+------+------| '--------------------'
    // |      |  !   |  @   |  #   |  $   |  %   |                    |  ^   |  &   |  *   |  (   |  )   |  |   |
    // |------+------+------+------+------+------|                    |------+------+------+------+------+------|        ,------.
    // |      |  =   |  -   |  +   |  {   |  }   |                    |  [   |  ]   |  ;   |  :   |  \   |      |        |      |
    // `-------------+------+------+------+------| ,------.  ,------. |------+------+------+------+------+------' ,------+------+------.
    //        |      |      |      |      |      | |      |  |      | |      |Adjust|      |      |      |        |      |      |      |
    //        `----------------------------------' `------'  `------' '----------------------------------'        '--------------------'
    //
    [_LOWER] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                     KC_F6,   KC_F7,       KC_F8,   KC_F9,   KC_F10,  KC_EQL,  KC_F11,  LGUI(KC_LEFT),  _______,
        _______, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                      KC_6,    KC_7,        KC_8,    KC_9,    KC_LBRC, KC_RBRC, KC_F12,  LGUI(KC_RIGHT), _______,
        _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                   KC_CIRC, KC_AMPR,     KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,          _______,
        _______, KC_EQL,  KC_MINS, KC_PLUS, KC_LCBR, KC_RCBR,                   KC_LBRC, KC_RBRC,     KC_SCLN, KC_COLN, KC_BSLS, _______, _______, _______, _______,
                 _______, _______, _______, _______, _______, _______, _______, _______, MO(_ADJUST), _______, _______, _______
    ),
    // Raise Layout
    // All digits and operators on the right half are the numpad versions.
    // ,-----------------------------------------.                   ,-----------------------------------------. ,--------------------.
    // |      |      |      |      |      |      |                   |      |  7   |  8   |  9   |  =   |      | |      |Ctl+A |      |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------| |------+------+------|
    // |      |      |  Up  |      |      |      |                   |      |  4   |  5   |  6   |  *   |  /   | |      |Ctl+E |      |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------| '--------------------'
    // |      | Left | Down | Right|      | CapsL|                   |      |  1   |  2   |  3   |  +   |  -   |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------|        ,------.
    // |      |      |      |      |      |      |                   |      |  0   |  .   | Enter|  +   |  -   |        |  +   |
    // `-------------+------+------+------+------| ,------. ,------. |------+------+------+------+------+------' ,------+------+------.
    //        |      |      |      |Adjust|      | |LClick| |RClick| |      |      |      |      |      |        |  /   |  -   |  *   |
    //        `----------------------------------' `------' `------' '----------------------------------'        '--------------------'
    //
    [_RAISE] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,      _______,                       _______,  KC_P7,    KC_P8,    KC_P9,    KC_PEQL,  _______,  _______,  LCTL(KC_A),  _______,
        _______,  _______,  KC_UP,    _______,  _______,      _______,                       _______,  KC_P4,    KC_P5,    KC_P6,    KC_PAST,  KC_PSLS,  _______,  LCTL(KC_E),  _______,
        _______,  KC_LEFT,  KC_DOWN,  KC_RGHT,  _______,      KC_CAPS,                       _______,  KC_P1,    KC_P2,    KC_P3,    KC_PPLS,  KC_PMNS,            KC_PPLS,
        _______,  _______,  _______,  _______,  _______,      _______,                       _______,  KC_P0,    KC_PDOT,  KC_PENT,  KC_PPLS,  KC_PMNS,  KC_PSLS,  KC_PMNS,     KC_PAST,
                  _______,  _______,  _______,  MO(_ADJUST),  _______,   MS_BTN1,  MS_BTN2,  _______,  _______,  _______,  _______,  _______
    ),
    // Adjust Layout
    // ,-----------------------------------------.                   ,-----------------------------------------. ,--------------------.
    // | RGB  | Solid|Splash| React|      |      |                   |      |      |      |      |      |      | |      |      |      |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------| |------+------+------|
    // | RGB  | Spd+ | Val+ | Sat+ | Hue+ | Mode+|                   |      |      |      |      |      |      | |      |      |      |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------| '--------------------'
    // |MacWin| Spd- | Val- | Sat- | Hue- | Mode-|                   |      | VolDn| Mute | VolUp|      |      |
    // |------+------+------+------+------+------|                   |------+------+------+------+------+------|        ,------.
    // |      |      |      |      |      |      |                   |      | Prev | Play | Next |      |      |        |      |
    // `-------------+------+------+------+------| ,------. ,------. |------+------+------+------+------+------' ,------+------+------.
    //        |      |      |      |      |      | | RGB  | | Solid| |      |      |      |      |      |        | Mode-|      | Mode+|
    //        `----------------------------------' `------' `------' '----------------------------------'        '--------------------'
    //
    [_ADJUST] = LAYOUT(
        RM_TOGG,  GRD_SOLID,GRD_SPLSH,GRD_REACT,_______,  _______,                       _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        RM_TOGG,  RGB_SPI,  RGB_VAI,  RGB_SAI,  RGB_HUI,  RGB_MODE_FORWARD,              _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        CG_TOGG,  RGB_SPD,  RGB_VAD,  RGB_SAD,  RGB_HUD,  RGB_MODE_REVERSE,              _______,  KC_VOLD,  KC_MUTE,  KC_VOLU,  _______,  _______,            _______,
        _______,  _______,  _______,  _______,  _______,  _______,                       _______,  KC_MPRV,  KC_MPLY,  KC_MNXT,  _______,  _______,  RM_PREV,  _______,  RM_NEXT,
                  _______,  _______,  _______,  _______,  _______,   RM_TOGG,  GRD_SOLID,_______,  _______,  _______,  _______,  _______
    )
};

// Encoder Definition. Each layer lists the left knob, then the right.
// On this board the first slot of each pair is a clockwise turn, despite the macro's name.
// The _RAISE wheel directions come out reversed on macOS, probably from its natural scrolling setting.
// Left that way on purpose; swap each _RAISE pair to flip them.
// KC_MFFD / KC_MRWD are what Vial labels Next / Prev Track macOS.
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_MAC] = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD), ENCODER_CCW_CW(KC_MFFD, KC_MRWD) },
    [_LOWER] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_RAISE] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU), ENCODER_CCW_CW(MS_WHLR, MS_WHLL) },
    [_ADJUST] = { ENCODER_CCW_CW(RM_VALU, RM_VALD), ENCODER_CCW_CW(RM_NEXT, RM_PREV) }
};
#endif
