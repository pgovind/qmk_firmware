# Quantum Mechanical Keyboard Firmware

[![Current Version](https://img.shields.io/github/tag/qmk/qmk_firmware.svg)](https://github.com/qmk/qmk_firmware/tags)
[![Discord](https://img.shields.io/discord/440868230475677696.svg)](https://discord.gg/qmk)
[![Docs Status](https://img.shields.io/badge/docs-ready-orange.svg)](https://docs.qmk.fm)
[![GitHub contributors](https://img.shields.io/github/contributors/qmk/qmk_firmware.svg)](https://github.com/qmk/qmk_firmware/pulse/monthly)
[![GitHub forks](https://img.shields.io/github/forks/qmk/qmk_firmware.svg?style=social&label=Fork)](https://github.com/qmk/qmk_firmware/)

This is a keyboard firmware based on the [tmk\_keyboard firmware](https://github.com/tmk/tmk_keyboard) with some useful features for Atmel AVR and ARM controllers, and more specifically, the [OLKB product line](https://olkb.com), the [ErgoDox EZ](https://ergodox-ez.com) keyboard, and the Clueboard product line.

## Documentation

* [See the official documentation on docs.qmk.fm](https://docs.qmk.fm)

The docs are powered by [VitePress](https://vitepress.dev/). They are also viewable offline; see [Previewing the Documentation](https://docs.qmk.fm/#/contributing?id=previewing-the-documentation) for more details.

You can request changes by making a fork and opening a [pull request](https://github.com/qmk/qmk_firmware/pulls).

## Supported Keyboards

* [Planck](/keyboards/planck/)
* [Preonic](/keyboards/preonic/)
* [ErgoDox EZ](/keyboards/ergodox_ez/)
* [Clueboard](/keyboards/clueboard/)
* [Cluepad](/keyboards/clueboard/17/)
* [Atreus](/keyboards/atreus/)

The project also includes community support for [lots of other keyboards](/keyboards/).

## Maintainers

QMK is developed and maintained by Jack Humbert of OLKB with contributions from the community, and of course, [Hasu](https://github.com/tmk). The OLKB product firmwares are maintained by [Jack Humbert](https://github.com/jackhumbert), the Ergodox EZ by [ZSA Technology Labs](https://github.com/zsa), the Clueboard by [Zach White](https://github.com/skullydazed), and the Atreus by [Phil Hagelberg](https://github.com/technomancy).

## Official Website

[qmk.fm](https://qmk.fm) is the official website of QMK, where you can find links to this page, the documentation, and the keyboards supported by QMK.

---

# Lily58 QMK Firmware — Two Layouts

Two firmware variants for the Lily58 rev1, both using VIA for keymap tweaking.

## Layouts

### 1. `prashanth_hrm` — Home Row Mods (4 layers)
- CAG mod-tap on home row (Ctrl/Alt/GUI on pinky/ring/middle)
- Dedicated Shift on right thumb (no mod-tap Shift on index)
- Timing-based: `TAPPING_TERM 280`, `PERMISSIVE_HOLD`, `QUICK_TAP_TERM 150`
- Layers: Base, Symbol, Number, Nav

### 2. `prashanth_dedmods` — Dedicated Modifier Layers (6 layers)
- **Zero timing-based keys** — no MT(), no LT(), no tap-dance
- Modifiers accessed via dedicated layers (Mod-Left, Mod-Right)
- Number layer via layer stacking (hold Mod-Left/Right → thumb becomes Number)
- Layers: Base, Mod-Left, Mod-Right, Symbol, Number, Nav

## Why the Dedicated Mods layout exists

Home row mods rely on timing to distinguish taps from holds. This creates:
- **Misfires during fast typing** — rolling through "if", "of", "just" can trigger accidental modifiers
- **Tuning anxiety** — the tapping term is a compromise between responsiveness and reliability
- **Inconsistent feel** — some key combinations feel great, others feel sluggish

The dedicated mods layout eliminates ALL timing by moving modifiers to their own layers.
Instead of "hold A long enough and it becomes Ctrl," you explicitly:
1. Hold the Mod-Left thumb key (activating the mod layer)
2. Hold A on that layer (which is now plain KC_LCTL)
3. Tap the target key

This is one more key held, but the tradeoff is **100% deterministic behavior** — every
keypress does exactly one thing, every time, regardless of speed.

## Switching Between Layouts

Switching requires a re-flash (the firmwares have different layer counts and keymap structures).
Use the flash script:

```bash
./flash.sh hrm        # Flash home-row-mods layout
./flash.sh dedmods    # Flash dedicated-mods layout
```

Each flash takes ~5 seconds once the Pro Micro is in bootloader mode.

## Flashing Instructions

1. Connect both halves via TRRS cable
2. Plug the left half into your computer via USB-C
3. Run `./flash.sh hrm` (or `dedmods`)
4. The script will compile the firmware and then wait for bootloader mode
5. When you see "Detecting USB port, reset your controller now", press the physical reset button on the left half
6. Wait for the flash to complete — you'll see "avrdude done. Thank you."
7. Unplug and replug the keyboard to boot into the new firmware

## File Structure

```
keyboards/lily58/keymaps/
├── README.md                             — This file
├── prashanth_hrm/
│   ├── config.h                          — Tapping term, permissive hold
│   ├── rules.mk                          — VIA enabled
│   └── keymap.c                          — 4-layer keymap
└── prashanth_dedmods/
    ├── config.h                          — 6 layer count, no timing config
    ├── rules.mk                          — VIA enabled
    └── keymap.c                          — 6-layer keymap

flash.sh                                  — Flash script (repo root)
```

## Build from source

`./flash.sh` automatically compiles before flashing. To compile without flashing:

```bash
export PATH="/opt/homebrew/Cellar/avr-gcc@8/8.5.0_3/bin:$PATH"
qmk compile -kb lily58/rev1 -km prashanth_hrm
qmk compile -kb lily58/rev1 -km prashanth_dedmods
```
