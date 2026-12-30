// !!! DO NOT ADD #pragma once !!! //
// QMK includes this file more than once, by design.

RGB_MATRIX_EFFECT(raise_effect)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// Hue for each lit key on the _RAISE layer, by LED index (the order of `rgb_matrix.layout` in
// keyboard.json). Unlisted LEDs are 0, which this effect treats as off, so no key can use hue 0.
// Keep this in step with the _RAISE layer in keymap.c.
static const uint8_t raise_hues[RGB_MATRIX_LED_COUNT] = {
    // Numpad digits, a gradient from 9 down to 0
    [32] = 5,  // 9
    [31] = 10, // 8
    [30] = 15, // 7
    [37] = 20, // 6
    [38] = 25, // 5
    [39] = 30, // 4
    [44] = 35, // 3
    [43] = 40, // 2
    [42] = 45, // 1
    [51] = 50, // 0

    // Numpad operators
    [50] = 91,  // .
    [49] = 212, // Enter
    [33] = 212, // =
    [45] = 88,  // +
    [48] = 88,  // +
    [46] = 5,   // -
    [47] = 5,   // -
    [36] = 50,  // *
    [35] = 170, // /

    // Arrow cluster operators, matching their numpad twins
    [61] = 88,  // + (up)
    [59] = 5,   // - (down)
    [58] = 170, // / (left)
    [60] = 50,  // * (right)

    // Arrows on W/A/S/D
    [8]  = 170, // Up
    [16] = 170, // Left
    [15] = 170, // Down
    [14] = 170, // Right

    // Start / end of line
    [66] = 85, // Home key, Ctrl+A
    [63] = 85, // End key, Ctrl+E
};

static bool raise_effect(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    for (uint8_t i = led_min; i < led_max; i++) {
        uint8_t hue = raise_hues[i];
        hsv_t   hsv = {hue, 255, hue ? rgb_matrix_get_val() : 0};
        rgb_t   rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }

    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
