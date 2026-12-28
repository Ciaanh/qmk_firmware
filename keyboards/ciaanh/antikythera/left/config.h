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
#pragma once

/* 24 LEDs on the main board (GP21, "ws2812.pin" in keyboard.json) and one under
 * the thumb key, which has its own output so that the thumb module stays optional. */
#define RGB_MATRIX_LED_COUNT 25
#define WS2812_LED_COUNT 24
#define THUMB_LED_PIN GP2

/* The DMA priority field is one bit wide. The driver default (3) spills into the
 * transfer size field, which then holds a reserved value instead of "word". */
#define RP_DMA_PRIORITY_WS2812 1
