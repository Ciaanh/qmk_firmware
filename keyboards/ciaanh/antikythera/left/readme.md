# Antikythera, left hand

*An open hardware one-hand pad: 24 keys, a clickable scroll wheel, and an optional thumb module with a D-pad and a thumb key*

* Keyboard Maintainer: [Nicolas Fabre](https://github.com/Ciaanh)
* Hardware Supported: *Antikythera left hand boards (main, hub, thumb, D-pad), RP2040 Pro Micro 16MB USB-C (keycapsss KC10264)*
* Hardware Availability: *open source files for the PCB and case available [here](https://github.com/Ciaanh/antikythera)*

Make example for this keyboard (after setting up your build environment):

    make ciaanh/antikythera/left:default

Flashing example for this keyboard:

    make ciaanh/antikythera/left:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 4 ways:

* **First flash**: hold the BOOT button of the module while plugging in the USB cable
* **Bootmagic reset**: hold down the top left key (Esc, matrix 0,0) and plug in the pad. This also clears the saved settings
* **Double tap**: press the RESET button of the module twice, quickly
* **Keycode in layout**: hold the wheel click and press the top left key (`QK_BOOT`)

The module then shows up as a USB drive named `RPI-RP2`: copy the `.uf2` file to it.

## Matrix and pins

Diodes are `COL2ROW`. Source: `hardware/kicad/brochage.md` in the hardware repository.

| | COL0 GP29 | COL1 GP28 | COL2 GP27 | COL3 GP26 | COL4 GP22 | COL5 GP20 |
| --- | --- | --- | --- | --- | --- | --- |
| ROW0 to ROW3 (GP4 to GP7) | A0 to D0 | A1 to D1 | A2 to D2 | A3 to D3 | A4 to D4 | A5 to D5 |
| ROW4 (GP23) | Up | Left | Down | Right | Thumb | Wheel click |

* Wheel: GP8 (A) and GP9 (B). If it turns the wrong way, add `#define ENCODER_DIRECTION_FLIP` to `config.h`.
* GP3 (jumper JP1, left or right hand) is not read: this firmware is for the left hand only.

## LEDs

The 24 LEDs of the main board are on GP21, and the LED of the thumb key is alone on GP2, so the pad also works without the
thumb module. `thumb_led.c` compiles the QMK WS2812 driver a second time for that output, and `left.c` joins both
into one 25 LED matrix.

The LEDs are SK6803MINI-E: at most 3.5 mA per colour and 0.3 mA at rest ([OPSCO datasheet](https://datasheet.lcsc.com/datasheet/pdf/f6fab97b8ec0aff4f0449eca20378f8c.pdf?productCode=C5242955), p. 6).
All 25 in full white draw about 270 mA, below the 500 mA of a USB port, so brightness is not limited. With 12 mA
SK6812MINI-E instead, set `rgb_matrix.max_brightness` to 175. The default WS2812 timings of QMK are within the limits of
the SK6803MINI-E (p. 7).

### Cyberpunk effect

`rgb_matrix_kb.inc` adds `CYBERPUNK`, ported from `ciaanh/m1`: a yellow base with a diagonal cyan slash, twinkling stars, a
dark wave and a ripple on each key press. It is the last effect of the cycle: from the default solid colour, hold the wheel
click and Shift, then press X. Its `CP_*` values can be overridden in `config.h`.

## VIA

The default keymap supports VIA, with four layers. Load `antikythera-left-via.json` in the Design tab of VIA.
