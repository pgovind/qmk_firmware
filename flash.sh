#!/bin/bash
# Flash Lily58 with either the HRM or Dedicated Mods layout.
#
# Usage:
#   ./flash.sh hrm        — Flash the home-row-mods layout (4 layers, timing-based)
#   ./flash.sh dedmods    — Flash the dedicated-mods layout (6 layers, no timing)
#
# Instructions:
#   1. Run this script with the desired layout name.
#   2. When prompted, short the RST and GND pins on the Pro Micro (or double-tap reset if you have a reset button).
#   3. The script will detect the bootloader and flash automatically.
#   4. Repeat for the other half if needed (each half has its own Pro Micro).

set -e

export PATH="/opt/homebrew/Cellar/avr-gcc@8/8.5.0_3/bin:$PATH"

case "$1" in
    hrm)
        echo "Flashing: Home Row Mods layout (4 layers, CAG + thumb Shift)"
        echo "Put your Pro Micro into bootloader mode (short RST+GND or press reset button)..."
        qmk flash -kb lily58/rev1 -km prashanth_hrm
        ;;
    dedmods)
        echo "Flashing: Dedicated Mods layout (6 layers, zero timing)"
        echo "Put your Pro Micro into bootloader mode (short RST+GND or press reset button)..."
        qmk flash -kb lily58/rev1 -km prashanth_dedmods
        ;;
    *)
        echo "Usage: $0 {hrm|dedmods}"
        echo ""
        echo "  hrm      — Home row mods (4 layers, CAG mod-tap + thumb Shift)"
        echo "  dedmods  — Dedicated modifier layers (6 layers, zero timing)"
        exit 1
        ;;
esac

echo ""
echo "Done! If this is a split keyboard, repeat for the other half."
