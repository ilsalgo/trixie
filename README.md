# Trixie 🥚

**English** · [Italiano](README.it.md)

A virtual pet for your desk, living on a small round touchscreen. It works **completely offline**: no Wi-Fi, no Bluetooth, no account. The microphone is only used to measure loudness, and no audio is ever stored or sent.

![Trixie's expressions](docs/preview.png)

## What it does

- **Hatches from an egg** after 5 taps and introduces itself.
- **Purrs** when stroked and **giggles** with 4 quick taps.
- **Dances in time** when it hears rhythmic music, usually within 10-20 seconds.
- **Gets startled** by sudden loud noises, then curious.
- Gets bored when left alone, yawns and **falls asleep**. It never dies and never makes you feel guilty.
- **Unlocks** cheeks, a new colour, star eyes and rainbow colours as you play. Progress survives power-off.

## Controls

| Action | Result |
|---|---|
| Hold BOOT for 1 s | Mute / unmute |
| Hold BOOT for 10 s | Back to the egg, progress erased (handy before giving it as a gift) |
| Press BOOT when off | Wake up |

On battery it turns itself off after 10 minutes asleep, or 10 minutes as an untouched egg.

## Hardware

Spotpear **ESP32-S3 1.28" round LCD box, touch version** (N16R8: 16 MB flash, 8 MB PSRAM), with GC9A01 display, CST816D touch and ES8311 audio. Pins are in [`include/pins.h`](include/pins.h). See the [manufacturer's page](https://spotpear.com/wiki/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html), which also has the original firmware if you want to go back.

## Build

You need [PlatformIO](https://platformio.org/).

```sh
pio run -e pet
tools/merge.sh pet
```

If the script cannot find `pio`, set `PIO=/path/to/pio`.

## Install

Flashing **replaces the original firmware and its settings**. Ready-made files are in the [latest release](https://github.com/ilsalgo/trixie/releases/latest). You can use [esptool-js](https://espressif.github.io/esptool-js/) in Chrome or Edge, then power the device off and on.

| File | Address | Use |
|---|---|---|
| `pet-full.bin` | `0x0` | First install (erases progress) |
| `pet-aggiornamento.bin` | `0x10000` | Update, keeps progress |
| `selftest-full.bin` | `0x0` | Hardware test: screen, touch, sound, microphone, battery (erases progress). To build it, use `-e selftest` and `tools/merge.sh selftest` |

## Make it yours

- **Pet's name:** `PET_NAME` in [`include/config.h`](include/config.h).
- **Greet someone by name:** create `include/owner.h` containing `#define PET_OWNER_NAME "Name"`. Git ignores this file. Use unaccented letters only.
- On-screen messages are in Italian; they are in [`src/main.cpp`](src/main.cpp).

## Development

The pet's behaviour lives in `lib/pet`, in plain C++ with no hardware dependency, so it can be tested on a computer:

```sh
pio test -e native    # tests
tools/preview.sh      # draws every expression to dist/anteprima.png
```

## Known limits

- It recognises rhythm, not melody: slow music or music without a clear beat may be missed, and very rhythmic speech may make it dance.
- Automatic power-off is new and has not been confirmed on the device yet.
- It has no clock, so it falls asleep when left alone rather than at night.

## Credits

Graphics output by [LovyanGFX](https://github.com/lovyan03/LovyanGFX). Pin and power details from [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32); audio codec setup based on Espressif's [esp-bsp](https://github.com/espressif/esp-bsp) driver. Written with [Claude Code](https://claude.com/claude-code).

## License

[MIT](LICENSE) for this project's code. Libraries included in the ready-made files keep their own licenses.
