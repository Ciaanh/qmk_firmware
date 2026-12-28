# Creating a custom lighting effect (M1)

The M1 uses QMK RGB Matrix with two SNLED27351 drivers. A custom effect is a C function that runs
every frame and sets a colour for each LED. No QMK core files need editing.

## LED layout

`keyboard.json` (`rgb_matrix.layout`) lists 106 LEDs in driver order:

| Index | Flag | Meaning |
|-------|------|---------|
| 0 - 83 | `LED_FLAG_KEYLIGHT` (4) | Per-key LEDs, `x` 0 - 224, `y` 0 - 64 |
| 84 - 105 | `LED_FLAG_UNDERGLOW` (2) | 11 left + 11 right side LEDs |

Use these flags (or `rgb_matrix_config.hsv`, `g_led_config.point[i]`) in an effect to treat keys and
side LEDs differently. The animation centre is `[91, 28]` and `max_brightness` is 200.

## 1. Enable custom effects

Add to `keymaps/<your keymap>/rules.mk`:

```make
RGB_MATRIX_CUSTOM_USER = yes
```

To make an effect part of the keyboard for all keymaps instead, create `rgb_matrix_kb.inc` in
`keyboards/ciaanh/m1/` and set `RGB_MATRIX_CUSTOM_KB = yes` in the keyboard `rules.mk`.

## 2. Write the effect

Create `keymaps/<your keymap>/rgb_matrix_user.inc`. Each effect needs a declaration, outside the
`#ifdef`, and an implementation inside it:

```c
RGB_MATRIX_EFFECT(SIDE_PULSE)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// Keys show a horizontal sweep of the current hue; the side LEDs breathe.
static bool SIDE_PULSE(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    uint8_t time = scale16by8(g_rgb_timer, qadd8(rgb_matrix_config.speed, 1) >> 2);

    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();

        hsv_t hsv = rgb_matrix_config.hsv;
        if (HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) {
            hsv.v = scale8(abs8(sin8(time) - 128) * 2, hsv.v);
        } else {
            hsv.v = scale8(sin8(g_led_config.point[i].x - time), hsv.v);
        }
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
```

Rules of thumb:

* `RGB_MATRIX_USE_LIMITS` and the final `rgb_matrix_check_finished_leds` let QMK render the LEDs in
  several chunks per frame. Always keep both.
* `RGB_MATRIX_TEST_LED_FLAGS()` skips LEDs that the current flag mask excludes, for example when
  the modifier-only mode is active.
* Always scale brightness from `rgb_matrix_config.hsv.v` so the brightness keys keep working.
* `g_rgb_timer` is the animation clock, `rgb_matrix_config.speed` the speed setting.
* For effects with state or key-press reactions, see the built-in effects in
  `quantum/rgb_matrix/animations/` (for example `solid_reactive_simple_anim.h`).

## 3. Use it

The effect name is prefixed with `RGB_MATRIX_CUSTOM_`. Custom effects are appended after the
built-in ones, so they appear at the end of the `RGB_MOD` / `RGB_RMOD` cycle.

To select it from code, for example on a layer or at startup:

```c
rgb_matrix_mode(RGB_MATRIX_CUSTOM_SIDE_PULSE);
// or, without saving to EEPROM:
rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_SIDE_PULSE);
```

## 4. Build and test

```
qmk compile -kb ciaanh/m1 -km default
```

If the effect does not show up, check that `RGB_MATRIX_CUSTOM_USER = yes` is set and that the
file is named exactly `rgb_matrix_user.inc`. The built-in effects enabled for this board are listed
in `keyboard.json` under `rgb_matrix.animations`.

The effect is saved by mode number. If you add or remove custom effects, the saved mode may point to a
different effect, so press `RGB_MOD` once or reset EEPROM if the lighting looks wrong after flashing.

## Included effect: CYBERPUNK

`rgb_matrix_kb.inc` (turned on by `RGB_MATRIX_CUSTOM_KB = yes` in `rules.mk`) ships
`RGB_MATRIX_CUSTOM_CYBERPUNK` for every keymap. It is based on the Cyberpunk 2077 profiles for
Razer Chroma (gold base with cyan starlight) and Corsair iCUE (yellow board with a diagonal cyan
slash, cyan stripes, a black wave and ripples). It is the last mode in the `RM_NEXT` cycle
(Fn + encoder).

| Layer | What it does |
|-------|--------------|
| Base | Yellow, and dim teal in a diagonal slash (F11 - Del, 8 - Home, E - \|, Caps - L, Shift - V, Ctrl, plus the lower-left / upper-right side LEDs) |
| Cyan wave | Bright cyan stripes move outward from the centre through the slash |
| Starlight | Random twinkles: cyan to teal on yellow, yellow inside the slash |
| Black wave | Every 8 s a dark band rolls out from the centre of the board |
| Ripples | Ambient rings in the zone colour, plus a ring in the opposite colour on each key press |

The colours are fixed. Brightness and speed (`RM_VALU/D`, `RM_SPDU/D`) work as usual. Each
`CP_*` value at the top of the file (slash shape, timings, black wave depth, star rate, ripple
speed) can be overridden with a `#define` in `config.h`. For example, `#define CP_BLACKWAVE_DEPTH 160`
keeps the black wave from going fully dark.

## Related

* [QMK RGB Matrix: custom effects](https://docs.qmk.fm/features/rgb_matrix#custom-rgb-matrix-effects)
* Indicator LEDs (Caps Lock, etc.) are drawn on top of effects in `m1.c`
  (`rgb_matrix_indicators_advanced_kb`), so they are unaffected by custom effects.
