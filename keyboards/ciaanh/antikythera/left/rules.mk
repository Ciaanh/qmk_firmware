# The custom RGB matrix driver (left.c) uses the WS2812 driver for both LED outputs.
WS2812_DRIVER_REQUIRED = yes
SRC += thumb_led.c

# Custom effect: rgb_matrix_kb.inc
RGB_MATRIX_CUSTOM_KB = yes
