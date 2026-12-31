# The screens file

## Themes (CIC Studio, since 0.9.1-s2.2)

`#L3T ` and 62 hexadecimal characters, on one line before any page or list, dress every page. An optional `#L3N ` line with the same
fields, after it, is the look of the night. Older builds and Live Monitor read both as comments and show the pages without the theme.

| Byte | Field | Accepted values |
| --- | --- | --- |
| 0 | style | 0 Carbone, 1 Horizon, 2 Nuit (black, a single hue taken from the high colour) |
| 1, 2 | weave, bezel | 0 or 1: woven carbon backdrop, metal rim on the dials |
| 3 | glow | 0 to 100 percent |
| 4 | ring | 5 to 34 percent of the radius |
| 5 | needle | 0 wide tip with a shadow, 1 thin line. Since 0.9.7 also, for torque and power below zero on a scale that starts at zero, + 2 x (0 charge zone, 1 whole dial, 2 minus sign, 3 stay at zero) + 8 x colour (0 blue, 1 green, 2 accent, 3 white) |
| 6 | driveline | 0 none, 1 xDrive with six cylinders (2, the saloon of earlier versions, too), drawn in the xDrive panel when it is at least 360 pixels wide. Since 0.9.6 also 16 to 31: 16 + engine (0 four, 1 six in line, 2 V8) + 4 for sDrive + 8 without the front axle values |
| 7 to 30 | colours | RGB of top, bottom, low, middle, high, accent, light and metal of the driveline |

With a theme the `#CIC1` styles stay in the file but are not drawn; logos and panels are. **Settings > Night mode** appears when the file
has a theme that is not already Nuit, or has a `#L3N` line. Without `#L3N` the night is amber. The choice is kept in `settings.ini`.
The first row of the BMW menu shows Carbone, Horizon or Nuit; other files show Studio (styles, logos or panels) or Standard.

A malformed line rejects the file, like the other extensions. `tools/theme_models.py` writes the three example files of `tests/`.

### One element of its own (since 0.9.5)

`#L3E ` and 62 hexadecimal characters, on the line after an element (or after its `#CIC1` line), change that element inside the theme.
One line per element, not on logos or panels. Without a theme the line is checked and not used.

| Byte | Setting | Values |
|---|---|---|
| 0 | size of the value | 0 automatic, 1 smaller, 2 smallest |
| 1 | name | 0 as usual, 1 hidden, 2 capitals |
| 2 | unit | 0 shown, 1 hidden |
| 3 | numbers of the scale | 0 shown, 1 hidden |
| 4 | rim | 0 none, 1 metal, 2 as the theme |
| 5 | ring width, % | 5 to 34, 0 as the theme |
| 6 | glow | 0 to 100, 101 as the theme |
| 7 | needle | 0 wide, 1 thin, 2 as the theme |
| 8 | frame | 0 none, 1 outline, 2 filled |
| 9 | colours given | one bit each, lowest first |
| 10-30 | colours, RRGGBB | low, middle, high, light, value, name, frame |

On charts the first three colours are the three curves. Nuit has one hue only and ignores the colours.

### Names and sizes (since 0.9.8)

Three lines that earlier versions and Live Monitor read as comments. They work with a theme, with `#CIC1` styles and without either.

- `#L3G ` before the pages, one line per character that the fonts lack: code point (6 hexadecimal digits), advance, width, height, x and y
  (2 digits each; x and y are signed, y is the foot above the baseline), then the pixels in base64 without `=`. They are 4 bits each, the
  first in the high half, without padding between rows, for an em of 32 pixels. Codes from A0 on, in ascending order, at most 320; 64 by 64
  pixels at most; 65,536 bytes of pixels in all. These lines may be longer than 255 bytes.
- `#L3L n "drawn" "typed"` after a page, an element or a value of a list. The first text is as it is drawn from left to right, Arabic
  already joined and reversed. The second, only when it differs, is for the editor. At most 95 bytes of UTF-8. n is 0 for the name; the
  curve of a chart; 1 for torque or power below zero; in a panel 0 is the title and 1 to 4 are the rows. After a `list` line, 0 is the title in
  the letters of the user, and the one of the line itself, in Latin letters, is for the BMW menu. A list with such a title, or with a name
  that has characters beyond U+017F (quotes, dashes and the euro sign apart), is drawn by the app since 0.9.9; its names are then as drawn.
  The names of the other lists are painted by BMW and kept as typed.
- `#L3S vvnnuu` after an element: percent of the value, the name and the unit in hexadecimal, 28 to FA, 00 as usual.

### Scales of a chart (since 0.9.13)

`#L3C 120 100 a - 0:3.5` after a `chart`: seconds on the screen (30 to 300), size of the numbers in percent (40 to 250, 0 hides them), then
one word per curve: `-` its usual scale, `a` one that follows the values, `low:high` one of the user, in the unit on the screen and power in
kW. The numbers have the colour of their curve: the first one on the left, the others on the right. Curves of the same unit that choose
their scale the same way share it. Numbers that would take more than half of the width are drawn smaller. Older versions and Live Monitor
read a comment.

### Size of the curves (since 0.9.16)

`#L3H hhtt` after a `chart` and its `#L3C`, both in hexadecimal. `hh`: the part of the height that the curves with a scale `a` fill, 1E to
5F (30 to 95 %), 00 as before; it needs `#L3C`. `tt`: the thickness of the line, 01 to 08 pixels, 00 as before (2). The scale closes in on the
values, but not on less than 1 % of the range of the measure, so that noise is not blown up. Curves with a scale of their own or the usual one
keep it. Older versions and Live Monitor read a comment.

### Shape of a dial or a bar (since 0.9.10)

`#L3D ss` after a gauge, a bar or a shift widget: 01 blocks, 02 ribbon, 03 twin lines, 04 thin lines, 05 beads, 06 crescent, 07 slanted.
One line per element; without it the usual drawing. With a theme the seven apply to all three. Without a theme the element needs a `#CIC1`
line; its dial then has 05 to 07 only, because the shapes of `#CIC1` cover the others. Earlier versions and Live Monitor read a comment.

## S2 compact data format

The header and legacy widgets are unchanged. CIC Studio accepts every S1 style. The 0.9.1 stock parser treats the extension lines as comments. The Live Monitor editor drops them all when it saves, so keep the file of CIC Studio.

CIC Studio imports `CFW_DATA/cic-studio-s2/screens.txt` and, next to it, `screens-2.txt` since 0.9.19 and `screens-default.txt` since 0.9.20; Live Monitor, `CFW_DATA/n57-monitor/screens.txt`. The same file is valid in both, the second without styles or panels.

- #L2A wwHH before the pages starts a shared palette mask, 1–240 columns and 1–80 rows. Up to eight masks fit in a single pool of 7,800 bytes. All fields are hexadecimal.
- #L2D followed by a space and up to 100 bytes of run data. In each byte the upper 3 bits are a palette index, 0 transparent and 1–4 colors. The lower 5 bits encode length minus one. Runs must fill complete rows without crossing an edge.
- #L2I iissRRGGBB… immediately after a text item selects the zero-based asset, size in percent (30–100 decimal) and one RGB triplet per index up to the largest. Original text is the fallback.
- #L2V pp immediately after one text item at least 4 × 4 marks the shared panel. 01 Sport, 02 xDrive, 03 temperatures, 04 turbo, 05 timing, 06 shortcuts, 07 DPF, 08 injection. Only one panel per page. These text extensions and the S1 style are mutually exclusive on a given widget.
- File limit 16,384 bytes without the `#L3G` lines, 98,304 with them. Other lines are at most 255 bytes without CRLF. An eight-digit FNV-1a file identifier covers the exact bytes. It is only for matching screen files. The label Standard means a file with no recognized style, Studio means styles, panels or artwork.

The cockpit renderer uses the same standard readings for temperature, turbo, DPF, rail and correction channels. Missing or expired values are represented by dashes. A separate collector flag (bit 62) enables the read-only profile `profiles/s2/xdrive.profile` and is stripped before scheduling engine jobs. Speed events are consumed by the application thread.

## Optional CIC Studio S1 syntax

On its own line immediately after a gauge, number, bar, shift or text widget, write the exact prefix `#CIC1 ` followed by 98 hexadecimal characters. Each byte is two hex digits, most significant digit first. Do not insert spaces between fields. The line occupies 105 bytes with its LF. Only one line per widget is accepted. Malformed recognised extensions reject the configuration. Other comment versions retain ordinary comment behaviour. Version 0.9.1 skips the line as a comment. A style-aware editor is required to preserve it on re-export.

The first 22 bytes, in order, are the following unsigned integers. The ranges here use decimal notation.

| Byte | Field | Accepted values |
| --- | --- | --- |
| 0 | shape | 0 bevel, 1 band, 2 classic ticks, 3 bars, 4 twin arc |
| 1 | sweep | 0 to 4 for 180, 210, 230, 250, 270 degrees |
| 2 | weight | 3 to 20 percent of radius, except the fixed classic tick shape |
| 3, 4 | div, sub | 3 to 8 major divisions and 2 to 5 subdivisions |
| 5 | light | 0 fixed, 1 progressive |
| 6, 7 | ramp, pivot | 0 solid, 1 interpolated, 2 zones. Midpoint from 15 to 85 percent |
| 8 | needle | 0 tip, 1 tapered, 2 straight, 3 short |
| 9, 10 | thick, reach | 2 to 14 relative width units, 82 to 104 percent reach setting |
| 11 | heel | 0 open, 1 solid, 2 metallic |
| 12 | center | 0 unit, 1 value with unit, 2 value |
| 13 | face | 0 Montserrat, 1 narrow numerals, 2 segmented numerals |
| 14 | size | 0 auto or 1 to 4 for 20, 28, 40, 48 px, subject to fit |
| 15, 16 | label, ticks | 0 hidden, 1 ordinary, 2 caps for label or larger for ticks |
| 17 | frame | 0 none, 1 square, 2 rounded, 3 top stripe, 4 left stripe |
| 18, 19 | radius, border | 0 to 18 px, 1 to 4 px |
| 20, 21 | align, rim | 0 left, 1 centre, 2 right. 0 none, 1 single, 2 double rim |

The final 27 bytes are nine RGB triples in order of low, middle, high, pointer, digits, tick, legend, base and edge. Unused fields must still be valid. The UI can reduce tick density or font size and suppress a conflicting heel on compact dials. The native limit remains two dials, twelve widgets per page, eight pages and 16,384 bytes overall. Histories and BMW list rows have no style record. See tests/faces.txt and tests/f11-s1.txt for working examples.

## Original 0.9.1 format

`screens.txt` replaces the pages of the graphic view, the BMW lists, or both. The
[screen editor](https://josemalm32.github.io/cic-live-monitor/editor.html) writes it, and it can also be written by hand.

The file goes to `CFW_DATA/cic-studio-s2/screens.txt` on the USB drive. `screens-default.txt` and `screens-2.txt` may lie next to it or be there alone; the three have
this format, and an import takes what is there and keeps the other screens of the CIC. Alerts are of the car: those of all files count, and
the one that is shown wins. After an import that is the entry chosen before, if its file was on the drive, else Screen 1, Screen 2 or Default. **Settings > Import screens from USB** checks it and keeps
a copy in the CIC. An error in any file changes nothing: Settings shows the line and the reason, after `screens-2:` or `default:` for these two. **Back to the standard
screens** deletes the copies. **Settings > Screens** always has three entries, Default, Screen 1 and Screen 2, and deletes nothing.
The package has a file with each of the three names, M Sport blue for the first two and M Sport amber, for an entry that was not imported.

A `shift` or a `bar` of `rpm` blinks from its red zone on: `z2`, or 86 % of the scale with a theme and 85 % without one. Since 0.9.14 it
begins earlier when the engine speed rises fast (Settings > Rev warning).

```text
LIVESCREENS 1
alert coolant 110
page "Track"
gauge rpm 0 0 4 5 min=0 max=5000 z1=3500 z2=4500
number oil 4 0 2 2 color=ff5a5a
bar boost 4 2 4 2 min=0 max=2.5
chart rpm,boost,oil 8 0 4 5
text "My car" 4 4 4 1
shift rpm 0 5 12 1 max=5000
stock engine
list "Summary"
value rpm
value coolant
```

## Lines

The first line is always `LIVESCREENS 1`. `#` starts a comment. The file has at most 16 KB.

| Line | Meaning |
| --- | --- |
| `page "title"` | A page of the graphic view. The elements that follow belong to it. Up to 8 pages, titles of 23 ASCII characters |
| `stock drive`, `engine`, `dpf` or `charts` | A standard page, in this place |
| `list "title"` | A BMW list, titles of 47 bytes in UTF-8. Up to 6 lists |
| `value signal` | A value of the list. Up to 20 |
| `alert coolant`, `oil` or `boost`, and a number | Personal alert, copied to the settings on import. 0 turns it off |

Without any page the standard pages stay, and the same goes for the lists. Settings is always there.

## Elements

`element signal column row width height options`. A page is a grid of 12 columns and 6 rows, counted from 0. Elements cannot
overlap. A page takes up to 12.

| Element | Smallest size | Options | Per page |
| --- | --- | --- | --- |
| `gauge` | 3 x 3 | `min` `max` `z1` `z2` `color` | 2 |
| `number` | 2 x 1 | `color` | |
| `bar` | 2 x 1 | `min` `max` `color` | |
| `shift` (shift lights) | 3 x 1 | `min` `max` `z1` `z2` `color` | 1 |
| `chart`, one to three signals with commas | 4 x 2 | `color` of the first | 1 |
| `text "words"` | 1 x 1 | `color` | |

- `min` and `max` are the scale, in the unit on screen; power is always in kW. `min` needs `max`.
- `z1` and `z2` are where the middle and the high colour start. They go together and need `max`.
- `color` is `RRGGBB`.

## Signals

`rpm` `coolant` `oil` `map` `baro` `torque` `boost_target` `rail` `rail_target` `iat` `maf` `injection` `egt` `egt_dpf`
`dpf_diff` `soot` `ash` `regen` `regen_distance` `pedal` `corr1` to `corr6` `ignition` `lambda1` `lambda2` `throttle`
`wastegate` `fuel_low` `boost` `power` `battery`

The [CSV log](../README.md#csv-log) table describes them. A signal that the engine does not give shows `--` and is not requested.
`battery` is new after 0.9.22: 0.9.22 and older turn down a whole file that has it.
The file only chooses among these signals: it cannot define requests to the car.
