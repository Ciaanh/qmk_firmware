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
#include "quantum.h"

#ifdef RGB_MATRIX_ENABLE
#    include "ws2812.h"
#    include "thumb_led.h"

/* LEDs 0 to 23: main board, in chain order (A5-A0, B0-B5, C5-C0, D0-D5).
 * LED 24: thumb key. */
static void antikythera_init(void) {
    ws2812_init();
    thumb_led_init();
}

static void antikythera_set_color(int index, uint8_t red, uint8_t green, uint8_t blue) {
    if (index < WS2812_LED_COUNT) {
        ws2812_set_color(index, red, green, blue);
    } else {
        thumb_led_set_color(0, red, green, blue);
    }
}

static void antikythera_set_color_all(uint8_t red, uint8_t green, uint8_t blue) {
    ws2812_set_color_all(red, green, blue);
    thumb_led_set_color(0, red, green, blue);
}

static void antikythera_flush(void) {
    ws2812_flush();
    thumb_led_flush();
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init          = antikythera_init,
    .set_color     = antikythera_set_color,
    .set_color_all = antikythera_set_color_all,
    .flush         = antikythera_flush,
};
#endif
