// Copyright 2026 Ciaanh
// SPDX-License-Identifier: GPL-2.0-or-later

/* CYBERPUNK: a Cyberpunk 2077 themed effect for the M1.
 *
 * Layers, bottom to top:
 *   1. base       yellow, or dim teal inside the slash
 *   2. cyan wave  bright cyan stripes moving outward from the centre, slash only
 *   3. starlight  random twinkles: cyan on yellow, yellow inside the slash
 *   4. black wave a dark band rolling outward from the centre
 *   5. ripples    ambient rings in the zone colour, plus a ring in the opposite colour
 *                 on every key press; both stay visible inside the black wave
 *
 * The palette is fixed. Brightness (RM_VALU / RM_VALD) and speed (RM_SPDU / RM_SPDD) apply.
 * Every CP_* value below can be overridden from config.h.
 */

RGB_MATRIX_EFFECT(CYBERPUNK)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// ---- Palette (from the two profiles) ---------------------------------------------------
// Yellow: halfway between iCUE #FFFF00 and Razer #F6B901, which keeps it off green-yellow.
static const rgb_t cp_yellow    = {.r = 250, .g = 220, .b = 0};
static const rgb_t cp_cyan      = {.r = 0, .g = 255, .b = 255}; // iCUE CyanWave / ripples
static const rgb_t cp_teal_dim  = {.r = 0, .g = 49, .b = 49};   // iCUE "Cyan" static layer
static const rgb_t cp_star_cyan = {.r = 0, .g = 246, .b = 254}; // Razer starlight start
static const rgb_t cp_star_teal = {.r = 54, .g = 192, .b = 189}; // Razer starlight end

// ---- Geometry (LED coordinates: x 0 - 224, y 0 - 64) -----------------------------------
// Slash: LEDs with CP_SLASH_MIN <= x + CP_SLASH_SLOPE * y <= CP_SLASH_MAX.
// On the M1 this covers F11-Del, 8-Home, E-|, Caps-L, Shift-V and Ctrl, then continues onto
// the lower-left and upper-right side LEDs.
#    ifndef CP_SLASH_SLOPE
#        define CP_SLASH_SLOPE 5
#    endif
#    ifndef CP_SLASH_MIN
#        define CP_SLASH_MIN 160
#    endif
#    ifndef CP_SLASH_MAX
#        define CP_SLASH_MAX 330
#    endif
#    ifndef CP_CENTER_X
#        define CP_CENTER_X 112 // horizontal centre of the board; waves start here
#    endif

// ---- Timing (ms at the default speed of 128) -------------------------------------------
#    ifndef CP_YELLOW_LEVEL
#        define CP_YELLOW_LEVEL 190 // base yellow level; ripples brighten it to full
#    endif
#    ifndef CP_CYAN_WAVE_MS
#        define CP_CYAN_WAVE_MS 1000 // time for one cyan stripe to move one wavelength
#    endif
#    ifndef CP_CYAN_WAVE_SCALE
#        define CP_CYAN_WAVE_SCALE 7 // stripe density: wavelength = 256 / scale px
#    endif
#    ifndef CP_BLACKWAVE_PERIOD
#        define CP_BLACKWAVE_PERIOD 8000 // one black wave every 8 s, as in iCUE
#    endif
#    ifndef CP_BLACKWAVE_TRAVEL
#        define CP_BLACKWAVE_TRAVEL 4500 // time the wave takes to leave the board
#    endif
#    ifndef CP_BLACKWAVE_WIDTH
#        define CP_BLACKWAVE_WIDTH 150 // band width in LED units
#    endif
#    ifndef CP_BLACKWAVE_DEPTH
#        define CP_BLACKWAVE_DEPTH 255 // 255 = fully dark in the middle of the band
#    endif
#    ifndef CP_STAR_LIFE
#        define CP_STAR_LIFE 1700 // Razer starlight duration
#    endif
#    ifndef CP_STAR_INTERVAL
#        define CP_STAR_INTERVAL 110 // a new star every N ms (about 15 at once)
#    endif
#    ifndef CP_RIPPLE_INTERVAL
#        define CP_RIPPLE_INTERVAL 900 // a new ambient ripple every N ms
#    endif
#    ifndef CP_RIPPLE_LIFE
#        define CP_RIPPLE_LIFE 1600
#    endif
#    ifndef CP_RIPPLE_SPEED
#        define CP_RIPPLE_SPEED 90 // LED units per second
#    endif
#    ifndef CP_RIPPLE_WIDTH
#        define CP_RIPPLE_WIDTH 18 // ring thickness in LED units
#    endif
#    ifndef CP_KEY_RIPPLE_LIFE
#        define CP_KEY_RIPPLE_LIFE 900
#    endif
#    ifndef CP_KEY_RIPPLE_SPEED
#        define CP_KEY_RIPPLE_SPEED 140
#    endif

#    define CP_AMBIENT_RIPPLES 4

// Ambient ripple start points, after the iCUE ripple layers (Top/Bottom Left/Middle/Right
// in yellow, Left/Middle/Right in cyan), moved onto the M1 layout.
static const led_point_t cp_ripple_origins[] = {
    {21, 12},  // top left: Esc - F3, ~ - 4, Tab Q W
    {80, 6},   // top middle: F4 - F7, 5 6
    {134, 0},  // top right: F8 - F10
    {100, 51}, // bottom left: V - comma
    {160, 45}, // bottom middle: ; ' . / RAlt
    {210, 58}, // bottom right: arrows
    {35, 45},  // cyan left: A S D F, Shift Z X, Ctrl
    {130, 25}, // cyan middle: 9 0 - =, U I O P [, J K L
    {180, 0},  // cyan right: F11 F12 Del
};
#    define CP_RIPPLE_ORIGIN_COUNT (sizeof(cp_ripple_origins) / sizeof(cp_ripple_origins[0]))

typedef struct {
    uint32_t start;
    uint8_t  x;
    uint8_t  y;
    bool     active;
} cp_ripple_t;

static uint32_t    cp_time; // effect clock in ms, scaled by the speed setting
static uint32_t    cp_last_timer;
static uint8_t     cp_time_frac;
static uint32_t    cp_next_star;
static uint32_t    cp_next_ripple;
static uint16_t    cp_star_start[RGB_MATRIX_LED_COUNT]; // 0 = no star on this LED
static cp_ripple_t cp_ripples[CP_AMBIENT_RIPPLES];

// Speed 128 runs at real time, 255 about twice as fast, 0 almost frozen.
static void cp_advance_clock(void) {
    uint32_t delta = g_rgb_timer - cp_last_timer;
    cp_last_timer  = g_rgb_timer;
    if (delta > 1000) delta = 1000; // after a pause, do not jump ahead
    uint32_t scaled = delta * ((uint32_t)rgb_matrix_config.speed + 1) + cp_time_frac;
    cp_time += scaled >> 7;
    cp_time_frac = scaled & 0x7F;
}

static uint32_t cp_scale_ms(uint32_t ms) {
    return (ms * ((uint32_t)rgb_matrix_config.speed + 1)) >> 7;
}

static inline rgb_t cp_lerp(rgb_t a, rgb_t b, uint8_t t) {
    rgb_t out = {.r = lerp8by8(a.r, b.r, t), .g = lerp8by8(a.g, b.g, t), .b = lerp8by8(a.b, b.b, t)};
    return out;
}

static inline rgb_t cp_scale(rgb_t c, uint8_t s) {
    rgb_t out = {.r = scale8(c.r, s), .g = scale8(c.g, s), .b = scale8(c.b, s)};
    return out;
}

static inline bool cp_in_slash(uint8_t i) {
    uint16_t d = g_led_config.point[i].x + CP_SLASH_SLOPE * g_led_config.point[i].y;
    return d >= CP_SLASH_MIN && d <= CP_SLASH_MAX;
}

// Black wave opacity across the band (u = 0 at the front, 255 at the back), after the iCUE
// gradient: 0 -> 0x34 at 31 % -> 0xFF from 51 % to 76 % -> 0 at 100 %.
static uint8_t cp_blackwave_profile(uint8_t u) {
    if (u < 80) return (uint16_t)u * 52 / 80;
    if (u < 130) return 52 + (uint16_t)(u - 80) * 203 / 50;
    if (u < 195) return 255;
    return (uint16_t)(255 - u) * 255 / 60;
}

static uint8_t cp_blackwave(uint8_t x) {
    uint32_t t = cp_time % CP_BLACKWAVE_PERIOD;
    if (t >= CP_BLACKWAVE_TRAVEL) return 0;
    uint16_t front = t * (CP_CENTER_X + CP_BLACKWAVE_WIDTH) / CP_BLACKWAVE_TRAVEL;
    uint16_t dx    = abs((int16_t)x - CP_CENTER_X);
    if (front < dx || front - dx >= CP_BLACKWAVE_WIDTH) return 0;
    uint8_t u = (uint16_t)(front - dx) * 255 / CP_BLACKWAVE_WIDTH;
    return scale8(cp_blackwave_profile(u), CP_BLACKWAVE_DEPTH);
}

// Ring strength (0 - 255) at a distance from an origin, for a ring of a given age.
static uint8_t cp_ring(uint8_t dist, uint32_t age, uint32_t life, uint16_t speed) {
    if (age >= life) return 0;
    int16_t radius = age * speed / 1000;
    int16_t diff   = abs((int16_t)dist - radius);
    if (diff >= CP_RIPPLE_WIDTH) return 0;
    uint8_t ring = (CP_RIPPLE_WIDTH - diff) * 255 / CP_RIPPLE_WIDTH;
    uint8_t fade = 255 - age * 255 / life;
    return scale8(ring, fade);
}

static inline uint8_t cp_distance(uint8_t i, uint8_t x, uint8_t y) {
    int16_t dx = g_led_config.point[i].x - x;
    int16_t dy = g_led_config.point[i].y - y;
    return sqrt16(dx * dx + dy * dy);
}

static void cp_update_state(void) {
    // Starlight: light one random LED per interval.
    if ((int32_t)(cp_time - cp_next_star) >= 0) {
        cp_next_star       = cp_time + CP_STAR_INTERVAL;
        uint8_t  led       = random8_max(RGB_MATRIX_LED_COUNT);
        uint16_t now       = (uint16_t)cp_time;
        cp_star_start[led] = now ? now : UINT16_MAX; // 0 means "no star"; UINT16_MAX is 1 ms early
    }

    // Ambient ripples: start the next one from a random origin in a free (or the oldest) slot.
    if ((int32_t)(cp_time - cp_next_ripple) >= 0) {
        cp_next_ripple = cp_time + CP_RIPPLE_INTERVAL;
        uint8_t slot   = 0;
        for (uint8_t s = 0; s < CP_AMBIENT_RIPPLES; s++) {
            if (!cp_ripples[s].active) {
                slot = s;
                break;
            }
            if (cp_ripples[s].start < cp_ripples[slot].start) slot = s;
        }
        const led_point_t origin = cp_ripple_origins[random8_max(CP_RIPPLE_ORIGIN_COUNT)];
        cp_ripples[slot]         = (cp_ripple_t){.start = cp_time, .x = origin.x, .y = origin.y, .active = true};
    }
    for (uint8_t s = 0; s < CP_AMBIENT_RIPPLES; s++) {
        if (cp_ripples[s].active && cp_time - cp_ripples[s].start >= CP_RIPPLE_LIFE) cp_ripples[s].active = false;
    }
}

static bool CYBERPUNK(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    if (params->init) {
        memset(cp_star_start, 0, sizeof(cp_star_start));
        memset(cp_ripples, 0, sizeof(cp_ripples));
        cp_last_timer  = g_rgb_timer;
        cp_next_star   = cp_time;
        cp_next_ripple = cp_time;
    }
    if (params->iter == 0) {
        cp_advance_clock();
        cp_update_state();
    }

    uint8_t wave_phase = (cp_time % CP_CYAN_WAVE_MS) * 256 / CP_CYAN_WAVE_MS;

    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();

        const uint8_t x     = g_led_config.point[i].x;
        const bool    slash = cp_in_slash(i);
        const rgb_t   zone  = slash ? cp_cyan : cp_yellow; // ambient ripple colour
        const rgb_t   other = slash ? cp_yellow : cp_cyan; // star / key press colour
        rgb_t         c;

        // 1 + 2: base, with cyan stripes moving outward through the slash.
        if (slash) {
            uint8_t dx = abs((int16_t)x - CP_CENTER_X);
            c          = cp_lerp(cp_teal_dim, cp_cyan, cubicwave8((uint8_t)(dx * CP_CYAN_WAVE_SCALE - wave_phase)));
        } else {
            c = cp_scale(cp_yellow, CP_YELLOW_LEVEL);
        }

        // 3: starlight, a soft fade in and out; on yellow it shifts from cyan to teal.
        if (cp_star_start[i]) {
            uint16_t age = (uint16_t)((uint16_t)cp_time - cp_star_start[i]);
            if (age >= CP_STAR_LIFE) {
                cp_star_start[i] = 0;
            } else {
                uint8_t p    = (uint32_t)age * 255 / CP_STAR_LIFE;
                rgb_t   star = slash ? other : cp_lerp(cp_star_cyan, cp_star_teal, p);
                c            = cp_lerp(c, star, quadwave8(p));
            }
        }

        // 4: black wave.
        c = cp_scale(c, 255 - cp_blackwave(x));

        // 5: ripples, drawn last so they show inside the black wave.
        uint8_t ring = 0;
        for (uint8_t s = 0; s < CP_AMBIENT_RIPPLES; s++) {
            if (!cp_ripples[s].active) continue;
            uint8_t r = cp_ring(cp_distance(i, cp_ripples[s].x, cp_ripples[s].y), cp_time - cp_ripples[s].start, CP_RIPPLE_LIFE, CP_RIPPLE_SPEED);
            if (r > ring) ring = r;
        }
        if (ring) c = cp_lerp(c, zone, ring);

#    ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
        uint8_t key_ring = 0;
        for (uint8_t j = 0; j < g_last_hit_tracker.count; j++) {
            uint32_t age = cp_scale_ms(g_last_hit_tracker.tick[j]);
            if (age >= CP_KEY_RIPPLE_LIFE) continue;
            uint8_t r = cp_ring(cp_distance(i, g_last_hit_tracker.x[j], g_last_hit_tracker.y[j]), age, CP_KEY_RIPPLE_LIFE, CP_KEY_RIPPLE_SPEED);
            if (r > key_ring) key_ring = r;
        }
        if (key_ring) c = cp_lerp(c, other, key_ring);
#    endif

        c = cp_scale(c, rgb_matrix_config.hsv.v);
        rgb_matrix_set_color(i, c.r, c.g, c.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
