#!/usr/bin/env bash
# Makes src/s2_theme_font.h (52: only for names and units made larger) from Barlow. Needs Node and three TTF files of the family in the folder given:
# b500.ttf (Medium), b400.ttf (Regular) and b300.ttf (Light).
set -euo pipefail
fonts="$(cd "${1:?folder of the TTF files}" && pwd)";here="$(cd "$(dirname "$0")" && pwd)";tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
text=0x20-0x7E,0xA1,0xAB,0xB0,0xB2,0xB3,0xB7,0xBB,0xBF-0xC4,0xC6-0xFF,0x104-0x107,0x118,0x119,0x141-0x144,0x152,0x153,0x15A,0x15B,0x179-0x17C
make(){ npx --yes lv_font_conv@1.5 --bpp 4 --size "$1" --font "$fonts/$2.ttf" -r "$3" --format lvgl --no-compress --lv-include lvgl/lvgl.h --lv-font-name "fb$1" -o "$tmp/fb$1.c"; }
for n in 18 22 30 52;do make $n b500 $text;done
make 46 b500 0x20,0x2B-0x2E,0x30-0x39
make 78 b400 0x20,0x2D,0x2E,0x30-0x39
make 124 b300 0x20,0x2D,0x2E,0x30-0x39
python3 "$here/theme_font.py" "$tmp" "$here/../src/s2_theme_font.h"
