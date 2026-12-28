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
/* Second instance of the RP2040 WS2812 driver, for the LED of the thumb key.
 * QMK drives a single WS2812 pin, so the driver is compiled again here under
 * other names, on the other PIO block. */
#include "thumb_led.h"

#undef WS2812_DI_PIN
#define WS2812_DI_PIN THUMB_LED_PIN
#undef WS2812_LED_COUNT
#define WS2812_LED_COUNT 1
#define WS2812_PIO_USE_PIO1

#define ws2812_init thumb_led_init
#define ws2812_set_color thumb_led_set_color
#define ws2812_set_color_all thumb_led_set_color_all
#define ws2812_flush thumb_led_flush
#define ws2812_leds thumb_led_leds

#include "ws2812_vendor.c"
