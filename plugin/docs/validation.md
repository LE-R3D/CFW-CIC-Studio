# Validation status

## Battery voltage and diesel lambda · experimental, not released

**Not tried in a car.** On a computer, with a simulated ECU that takes 40 ms to answer (535d, D73N57E0; `tests/test_battery.c`):

| Requests a second | 0.9.22 | with both values |
|---|---|---|
| Driving page | 16.1 | 16.1 |
| Engine page (battery) | 24.6 | 24.6 |
| DPF page (lambda) | 0.9 | 1.8 |
| CSV log | 24.2 | 24.3 |

The values reach the view through the direct read and through F303, and a lambda over 16 shows no value. Every sample of the 84 battery and
26 lambda reads goes through the decoder of the app. The reads themselves are taken over from Live Monitor 0.9.7, not checked against BMW tables.

## CFW-CIC-USB-CHECK 1.2 · 2026-12-30

**In the car (535d F11, CFW 0.12.0, CIC Studio 0.9.20):** answer "compatible". 303 KiB free in the flash, 128224 KiB on the hard disk, the
display test worked at 1280 × 480, the report was written and read back, and the CIC restarted by itself. Not tried on a car without CFW, or where
the answer should be another one.

On a computer, the figures of the report of 1.1 from the 535d, without a log and with HmiMain no longer looked at, now give "compatible"
(`test_535d`). All the tests pass with pdksh 5.2.14.

## Check stick 1.1 · 2026-12-30

**In the car (535d F11, CFW and CIC Studio 0.9.20 installed)**, from its report: the script ran to the end, the test of the display worked at
1280 × 480, 303 KiB were free in the flash and 128224 KiB on the hard disk, and the report was written and read back. Its answer, "not compatible", was wrong: corrected in 1.2.

On a computer, the tests of 1.0 pass again, now with pdksh 5.2.14, and also with `mksh`. pdksh turns 1.0 down with `syntax error: '(' unexpected`
and accepts the installer of CFW, as in the car. A script with an error in it leaves the error in `JOURNAL.TXT`.

## Check stick 1.0 · 2026-12-30

**In the car (535d F11): no reaction and nothing written to the stick.** Cause and correction in 1.1. What follows was on a computer.

The delivered script was run on a computer with `mksh`, on an imitated CIC (`outils/cle-verification/test_cle.py`):

| Check | Result |
|---|---|
| Compatible, six reasons for not compatible, five for to confirm, CFW and CIC Studio already there | the expected answer and reason in the report |
| Files of the imitated CIC before and after each run | unchanged: content, mode and date |
| Report not read back, stick full, helper damaged, twenty reports | no restart |
| Same stick inserted again with the same result | no second restart |
| `cfwtool` of CFW built for the computer (its public source, 0.12.4) in place of the imitation, except for the connector ids and the restart | same results |

`cfwtool` and `cfwsplash` of the ZIP are the files of CFW 0.12.0, built for QNX: they cannot run here. The test of the display and the
restart are therefore still to be seen in a car.

## Load of 0.9.14 · 2026-12-30

Instructions a second of the delivered `app.so` in SH4 emulation (QEMU 8.2 with a counting plugin, `outils/banc/charge`), 1280 wide, engine
values moving all the time. **Neither the speed nor the temperature of a real CIC.**

| Page | 0.9.10 | 0.9.11 | 0.9.14 | 0.9.14, 30 pictures/s |
|---|---|---|---|---|
| Sport, Carbone | 88 M | 56 M | 60 M | 41 M |
| Dials without theme or style | 268 M | not measured | 46 M | 33 M |
| Dials with S1 styles, no theme (`tests/f11-s1.txt`) | 67 M at 24 pictures/s | 76 M | 110 M at 48 | 79 M at 30 |
| Sport, M Sport blue | n/a | n/a | 66 M | 52 M |

The S1 styles cost more a second than in 0.9.10, because twice as many pictures are drawn. They do not use the kept face of `src/face.h`.

## CIC Studio S2 0.9.22 · 2026-12-31

Not tried in a car yet: 0.9.21, installed in the development car the same day, has the same reads. Host and SH4 build, with a simulated CFW and ECU:

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Menu and Settings (`tests/test_main.c`, `tests/test_languages.c`) | the new row in the languages; only the configuration in use has a code; every text fits, 800 and 1280 wide |
| Editor in Chromium | shows the code alone, without an error |
| The delivered `app.so` in SH4 emulation (QEMU, `outils/banc`) | the menu begins with "Lancer CIC Studio"; Settings shows the code that the editor computes for the same file, and the version; the xDrive page of an F series car and its requests are those of 0.9.20; the E84 is read |

## CIC Studio S2 0.9.21 · 2026-12-31

**In the car (535d F11):** CFW 0.12.5 was installed over 0.12.0 from one stick with both, with the engine running, and then the app from Settings > CFW.
`CFWINSTALL.TXT` ends with `INSTALLED_REBOOTING`, with 303 KiB of flash free before and 291 after. The owner reports that everything went well, and that the
CIC took a while to see the stick after the restart: going back and opening "Install and manage apps" again a few times was enough. The logs on the stick were
saved before the update, so no log of 0.9.21 was read.

The E series reads were not tried in a car, and no report of them in a car was found. Host and SH4 build, with a simulated CFW and ECU:

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| F series, requests and packets of the xDrive panel against 0.9.20, with missing and refused replies (1280 lines) | the same, `1A 80` is never sent |
| F series, 362 pictures of ten screens files, 1280 and 800 wide, day and night, against 0.9.20 | the same, pixel by pixel |
| E series (`tests/drive_host.c`) | the three transfer cases, faults of the clutch, silence and return, an index that is not in the list, no unit at all; the gate refuses any other KWP request |
| The reader with the client and `cfwdiagd` of CFW 0.12.0 and of 0.12.5, built for the host from their sources, over a simulated MOIP | E84, E90, E70 and F11 are read, and a car without xDrive gives "no answer"; the same requests with both |
| The delivered `app.so` in SH4 emulation (QEMU, `outils/banc` with E series replies) | E84, E90 and E70 show their values, a silent car shows the message; the F series page and its requests are the ones of 0.9.20 |

## CIC Studio S2 0.9.20 · 2026-12-30

In the development car (535d F11), the owner saw the three screens, Default, Screen 1 and Screen 2, displayed correctly, and
also confirmed the size of the curves (since 0.9.16) and the corrections of cylinders 5 and 6 (since 0.9.7) (31 December 2026). No log of that try was read.

Before that, host and SH4 build, with a simulated CFW and ECU:

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Import and choice (`tests/test_profile_storage.c`, `tests/test_main.c`) | the three files, each one alone, a file above 32 KB, an error in one of them, alerts in several; an imported file goes before the one of the app; the choices of 0.9.18 and 0.9.19 are understood; the wheel goes through the three |
| Notes and names in eight languages (`tests/test_languages.c`, `tests/test_bmw.c`) | they fit in Settings and in the BMW list |
| Editor in Chromium, 1440, 1100 and 390 wide | edit, undo, reload, copy and reset of a screen; export of the three and of each; ZIP read back byte by byte; ZIP of the app opened; projects of 0.9.18 and 0.9.19 stay where they were. Writing to the drive was tried with a simulated one |
| The three files of the editor in the delivered `app.so`, over the data of 0.9.19, SH4 emulation (QEMU, a harness made from `outils/banc`) | one import takes the three, the codes in the menu are those of the editor, each entry is drawn with its theme and titles, and "Back to the standard screens" brings back the ones of the app |

## CIC Studio S2 0.9.19 · 2026-12-30

Not tried in a car. Host and SH4 build, with a simulated CFW and ECU:

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Import (`tests/test_profile_storage.c`, `tests/test_main.c`) | both files, the first or the second alone, a second file above 32 KB, an error in the second one, alerts in both; the choice is kept, and the wheel goes through the four |
| Notes and names in eight languages (`tests/test_languages.c`, `tests/test_bmw.c`) | they fit in Settings and in the BMW list, which now has at most the 32 rows that CFW takes |
| Editor in Chromium, 1440, 1100 and 390 wide | create, edit, undo, reload, delete; export of both and of each; ZIP read back byte by byte; ZIP of the app opened; a project of 0.9.18 opens as Écran 1. Writing to the drive was tried with a simulated one |
| The two files of the editor in the delivered `app.so`, SH4 emulation (QEMU, `outils/banc`) | one import takes both, the copies are identical, the code in the menu is the one of the editor; Screen 1 and then Screen 2 are drawn, each with its theme and titles |

## CIC Studio S2 0.9.18 · 2026-12-30

In the development car, the owner found everything as described (30 December 2026). No log of that try was read, and which of the eight languages
were tried was not noted.

Before that, host and SH4 build, with a simulated CFW and ECU:

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Eight languages, both widths (`tests/test_languages.c`) | every text has its letters in the theme font and in ASCII; the rows of Settings fit; at 1280 also the usual pages |
| Choice of the language (`tests/test_bmw.c`, `tests/test_main.c`) | seen at once, in the menu too; kept for the next start; a CIC that changes its language does not undo it |
| `receipt.json` | names the development car and 0.9.18 as the last version driven in it; CFW 0.12.0 has no reader of the file (sources and binaries searched) |

The translations into German, Italian, Dutch, Portuguese and Polish have not been read by a native speaker. The log of the car gives language 6,
French, as expected.

## CIC Studio S2 0.9.17 · 2026-12-30

In the car, 9 openings without an error in the log. Eight were returns after another application or a camera: first picture 3.2 to 3.4 s after CFW
had opened the screen. Its values were read during the opening in two of them; in three the values of the DPF page from before were still valid, as
in earlier versions; in the three others (more than 15 s away, the Sport page) they came 0.4 s after it. Asked from the list, CFW needs 1.1 to 1.8 s
before that. The CIC was less busy than in the drive with 0.9.16 (128 rows in 219 to 286 ms, not 264 to 589), so most of the difference to it is not
the work of this version: at most half a second is.

Before that, host and SH4 build with a simulated CFW and ECU. It answers the log of a drive with
0.9.15 (11 openings of the graphic view) and 0.9.16 (8 openings, with the CIC two to three times slower, probably because of Android Auto):

| From the log, returns to the graphic view | 0.9.15 | 0.9.16, returns from another application |
|---|---|---|
| CFW opens the screen | not measured | 1.3 to 1.8 s |
| First picture sent, after that | 1.9 to 2.5 s | 3.3 to 6.3 s |
| Of it, the speed test of CFW | 0.3 to 0.5 s | 0.5 to 1.2 s |
| Session of the ECU | kept each time | kept each time |

CFW chose its slower way of sending (`overlay path: GF blit`) in 7 of 20 openings. Without the load, pages that draw 50 to 100 kpx a picture then took
174 ms each (median) and not 33; the pages were not the same ones, so this is an indication.

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Return with a simulated CFW (`tests/test_main.c`) | values read during the opening and in the first picture; after a camera a wait of 0.1 s, 0.3 s without an answer; nothing read when the screen does not open |

## CIC Studio S2 0.9.16 · 2026-12-30

Host, SH4 build and browser, with simulated data. It ran in the car for ten minutes without an error in its
log; the size of the curves was confirmed there later. The owner
drove with 0.9.15 and confirmed: the pages kept, the return to the same page with quick values from the multimedia and navigation screens, the
DSC states ON, DTC and OFF, the rev bar before the red zone, the gap in the charts, the cameras and PDC. Not confirmed yet: the switch from
Android Auto, and the log on a stick.

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Charts of `tests/curves.txt`, 800 and 1280 pixels, with and without the drawing calls of the host | partial and full pictures identical |
| The same file read by CIC Studio 0.9.15 and Live Monitor 0.9.1 | accepted, the line is a comment |
| Editor in Chromium: sliders, reload, code window, export for each app, phone width | pass |

## CIC Studio S2 0.9.15 · 2026-12-30

Host, build, browser and SH4 emulation (QEMU, simulated ECU). **0.9.15 itself was not checked on a real CIC or in a vehicle.** The owner
reported that Android Auto 1.1.3 and CIC Studio work side by side in the car, with a delay when switching between them.

| Check | Result |
|---|---|
| `tests/verify_s2.sh --sh4` | pass |
| Away from the graphic view (`tests/test_away.c`) | 97 requests in 15 s on the screen, none in ten minutes away |
| `cfwdiagd` of CFW 0.12.0 on the host, a client that asks nothing for 17 s | the car session is given back, and opened again by the next request, which is answered |
| The same with a second client that keeps asking | one session, 40 of 40 answers |
| Editor in Chromium: 28 projects exported for each app | one `screens.txt` in the folder of that app; read by CIC Studio, or by the readers of Live Monitor 0.9.1 and 0.9.7 |
| Sources of CIC Studio, Live Monitor 0.9.1 and AAPlugin 1.1.3 | separate folders, menu entries and layer identifiers; both USB installers are called `copie_scr.sh` |

## CIC Studio S2 0.9.14 · 2026-12-30

Host, build, browser and SH4 emulation (QEMU, simulated ECU). The owner drove with 0.9.13: everything worked, but the rev bar was late
and the state of the DSC did not follow the button. **0.9.14 itself was not checked on a real CIC or in a vehicle.** The address and the
values of `22 DC12` come from the descriptions of the BMW diagnosis files (emdzej/ediabasx-docs-sgbd: f01, icmql, icm_25); no car has
confirmed them here.

| Check | Result |
|---|---|
| `tests/verify_s2.sh` | pass |
| Rev warning (`tests/test_rev.c`), 800 to 4000 rpm a second, each phase of the reads | 320 ms before the red zone, before 200 ms after it; steady, noisy and falling speed: no false warning |
| Engine speed with a rev bar in front (`tests/test_fresh.c`), ECU that answers in 60 ms | one value each 82 ms, before 162 |
| xDrive reads (`tests/drive_host.c`) | ICM and VTG only, service 22 only |

## CIC Studio S2 0.9.13 · 2026-12-30

Host, build, browser and SH4 emulation (QEMU, simulated ECU). The owner drove with an earlier build and reported needles that were not
fluid; **0.9.13 itself was not checked on a real CIC or in a vehicle.**

| Check | Result |
|---|---|
| `tests/verify_s2.sh`, with `tests/chart-axis.txt` in every size | pass |
| Needles (`tests/test_glide.c`): values each 100, 162 and 250 ms, regular or not | speed varies by 4 to 18 %, before 30 to 77 %; no overshoot |
| New values (`tests/test_fresh.c`), ECU that answers in 60 ms | in the view 2 ms after the reply, before 36 ms on average and up to 82 |
| SH4 app: charts with their scales, choice of screens, clean stop, no new system call | pass |

## CIC Studio S2 0.9.12 · 2026-12-29

Host, build, browser and SH4 emulation (QEMU, simulated ECU). **Nothing here was checked on a real CIC or in a vehicle.**

| Check | Result |
|---|---|
| `tests/verify_s2.sh`: M Sport blue and amber on every page, 1280 and 800, partial updates equal to a full repaint | pass |
| Rev bar (`tests/test_blink.c`): blinks from the red zone on, steady below it, no hesitation at the edge, only its own box changes, stops without a value | pass |
| Choice of screens (`tests/test_main.c`, `tests/test_profile_storage.c`): from the BMW list and the graphic view, kept after a restart, imported file and warnings untouched, second file missing | pass |
| SH4 app: blue, amber and back from Settings; rev bar at 4500 rpm; clean stop | pass |

## CIC Studio S2 0.9.11 · 2026-12-29

Host, build, browser and SH4 emulation (QEMU, simulated ECU). **Nothing here was checked on a real CIC or in a vehicle**, and no temperature was measured.

| Check | Result |
|---|---|
| Every picture of six screen files and of the built-in views against 0.9.10, 1280 and 800, needles moving and pages changing | same pixels; only Settings differs, by its new row |
| Silent ECU, on a simulated clock (`tests/test_retry.c`): 2 s, then 5, 10 and 30 s; a key asks at once | pass |
| CSV rows wait 5 s; an export or closing writes them; smoothness kept in `settings.ini` | pass |
| SH4 app: Carbone Sport page, dials without a theme, BMW list, logging, clean stop | pass |

## CIC Studio S2 0.9.3 · 2026-12-29

Virtual BMW CIC HIGH Emulator, headless: 0.9.2 stops at `lv_font_get_glyph_dsc_fmt_txt`, which it does not offer; 0.9.3 starts, opens every
page and stops cleanly at 1280 and 800. It shows the widget version of the themes. **Nothing here was checked on a real CIC or in a vehicle.**

## CIC Studio S2 0.9.2 · 2026-12-29

Only the default screens file and the version changed since 0.9.1-s2.2. **Nothing here was checked on a real CIC or in a vehicle.**

## CIC Studio S2 0.9.1-s2.2 · 2026-12-28

Host, build, browser and SH4 emulation (QEMU, simulated ECUs). **Nothing here was checked on a real CIC or in a vehicle.**

| Area | Host | SH4 emulation |
|---|---|---|
| Every page of the three themes, night included, at 1280 and 800: partial updates equal to a full repaint, pixel by pixel | pass | n/a |
| 300 page switches per file: what is left of the previous page equals a full repaint | pass | n/a |
| `#L3T` and `#L3N`: three files accepted, ten malformed ones refused | pass | n/a |
| Night mode kept in `settings.ini`; version 3 is still written when it is off | pass | pass |
| Files without a theme: same pictures as 0.9.1-s2.1 for both cockpits at both widths | pass | n/a |
| All the pages open and the app stops cleanly, themes at 1280 and Carbone and Horizon at 800 | n/a | pass |

Area repainted per page switch, 1280 wide: 32 to 35 % for the themed cockpits of eight pages, against 31 % without a theme; 79 to 100 % for
the themed projects whose pages differ, as before. Decorations held in memory: up to 13 MB at 1280, 6 MB at 800. The first opening paints
the decoration of the page; under emulation it took about 0.6 s with Carbone, and the pages next to it were ready about 3.5 s later. A
page opened before that is painted when it is opened. These times are not those of a CIC: read the `theme:` and `perf:` lines of its log.

## CIC Studio S2 0.9.1-s2.1 · 2026-12-28

Host, build and SH4 emulation. **Nothing here was checked on a real CIC or in a vehicle.**

| Area | Host | Build |
|---|---|---|
| `X` makes a value unavailable at once while the xDrive panel is in front | pass | n/a |
| `xdrive.profile` equals the table of the app; only service 22; writes refused by the gate; pace, quality, silence, no service | pass | n/a |
| Texts in French, English and Spanish: menu, panels, Performances | pass | n/a |
| Web preview against the same pages drawn by the PC test, with the headers of S2 in its hash | pass | n/a |
| Package under `cic-studio-s2`, 95 profiles and files checked against the receipt | n/a | pass |

`bash tests/verify_s2.sh --sh4` runs all of it. The xDrive requests come from cic-xdrive v0.8.3 and were not asked of a car from here.
The number of the French language (6) comes from josemalm32/bmw-cic-androidauto; the app logs the number the CIC gives.

## Studio 0.9.1-s2 · 2026-12-27

Run bash tests/verify_s2.sh --sh4 on Linux with CFW_SDK and CFW_APP_CC set. The test fixtures are synthetic or derive from supplied screen designs. Tests cover two display widths, the shared widget path against forced recreation, cold opening with custom pages, form labels, selection, speed gating, file signatures, bounded decoding, rejection of malformed assets and controlled read-only replies. tests/drive_host.c supplies a fake query service and no network traffic. Production profiles remain those of 0.9.1. Separate read-only UDS profiles are documented in src/s2_vehicle.h. Diagnostic validity is yet to be checked on the actual vehicle.

A 300-switch run follows a warm-up (one pass of the page count). The control invalidates the build key in the test program only. mean_area is the sum of LVGL flush rectangles divided by the full-screen area. host_ms is CPU time in the host process. Neither measures the CIC screen latency. Event-to-draw statistics refer to the first drawing callback after the latest input. Consecutive actions can coalesce. They do not measure display scan-out. Settings and unrelated complex pages can still redraw fully.

The 0.9.1 browser preview is tested with unstyled pages. The S2 browser design view is a simulation. The fixed reference images are C renders, not proof of on-vehicle behavior. Check PDC takeover, cold/warm restart, iDrive, signal freshness, frame and input delays on a stationary vehicle before relying on any change. Retain the original module.

## Studio 0.9.1-s1 · 2026-12-27

SH4 application-only build with the locked SDK, verified by tools/verify_package.py. Run bash tests/verify_s1.sh from the repository root on Linux with CFW_SDK defined, plus --sh4 if the cross compiler is available. The upstream web preview remains at 0.9.1 for compatibility tests. S1 browser overlays are separate.

21 selected host tests passed, including simulated HMI events. The original host renderer covered 84 engines and four Driving layouts at both widths. The six styled pairs and one legacy pair each ran 300 steps at 800 and 1280 pixels. Repeated static frames triggered no new presents. Comparison against 60 forced full frames per pair and resolution showed at most one differing pixel and seven levels per colour channel on clipped antialiased edges. Navigation tests exercised the styled and stripped screen sets for 300 page changes each per resolution. See the accompanying S1 validation report for measurements and test limitations.

No physical CIC or vehicle validation. Speed event 231 format and sampling frequency remain unconfirmed. The following entries are historical upstream notes.

The USB ZIP contains 90 separate `.profile` files in `plugins/n57-monitor/`. The 85 E/F definitions are also embedded. The extra D71N47A0 and MSV70 variants use a `candidate-` prefix to prevent filename collisions. External telemetry overrides still require an exact identity match.

Published profiles use `verified 1`. Built-ins require a matching ECU selector. External telemetry overrides still require the exact identity. The v1 identification probe has no telemetry jobs. Vehicle validation remains pending.


## 0.4.0 profile coverage

The host suite selects 85 profiles across 182 ECU identifiers and checks the address,
protocol and signal masks. The LVGL host test draws the Driving page of every profile in
its four layouts at 800 and 1280 pixels. Both SH4 packages include the same live-data definitions.

To rebuild the catalog, prepare the pinned EdiabasLib reference and place the
BMW Diagnostics checkout next to this repository. The generator reads local PRGs
from the EDIABAS ECU and EnglishEcu directories.

```powershell
dotnet build tools/Batch.csproj -p:BaseIntermediateOutputPath=../out/batchobj/
python tools/generate_ef.py
python tools/package_ef.py
python tools/engines.py
python -m unittest discover -s tests
```

The offline replay exercises 931 signal mappings with 7,382 inputs, including
out-of-range values. The exported catalog contains the selector and read definitions.
Vehicle identities and PRGs remain local.

Two levels of evidence, never mixed: **host** (PC tests, renders and a simulated car) and **build** (SH4 ELF and package
checks). Neither proves behaviour in a vehicle.

| Area | Host | Build |
|---|---|---|
| Model, TTL, derived values (boost, power) | pass | n/a |
| Messages, commands, snapshots | pass | n/a |
| Profile v1/v2/v3 parser, decoding vs EdiabasLib (26 signals, 224 comparisons) | pass | n/a |
| Menu, BMW pages, covered page, session kept and restarted, settings, graphic view | pass | n/a |
| Screens file: parser with limits, errors and random input (ASan and UBSan), import, refusal and return to the standard screens | pass | n/a |
| Pages of the screens file at 800 and 1280; standard pages identical, pixel by pixel, to 0.8.0 except Settings | pass | n/a |
| Names in seven languages, three sizes: theme, styles and neither, at both widths (`tests/names.txt`) | pass | n/a |
| Driveline of the xDrive panel: xDrive and sDrive, three engines, painted and with widgets | pass | n/a |
| `#L3E` lines: limits, refusals, painted and with widgets, 800 and 1280; pages without them identical to 0.9.4 | pass | n/a |
| Web editor preview against the same pages drawn by the PC test, pixel by pixel | pass | n/a |
| Position and speed in the CSV log, from synthetic Parcels | pass | n/a |
| Shared diagnosis service of CFW in front of a simulated car: identification, reads, reconnection | pass | n/a |
| Refused, unanswered, missed and late replies: session kept, values never mixed, reason in the CSV | pass | n/a |
| Several values per request: `2C F0`, `F303` and `2C 10`, smaller groups when refused | pass | n/a |
| LVGL pages at 1280x480 and 800x480 | pass | n/a |
| Only functions and services that CFW gives to isolated apps | n/a | pass |
| Package: closed file list, receipt, hashes, SH4 ELF | n/a | pass |

DDE identification `1A 80` over MOIP 06/F7 was answered in an E90 on 2026-12-20.

## Targets, not guarantees

Refresh period 33 ms, or every turn of CFW (about 20 ms) when a picture takes 12 ms or less (the real rate is in the `perf:` log), fast signals up to 10 Hz, temperatures at 1 Hz, DPF every 5 s. Neither the build nor an
emulator guarantees them. The first car check is done parked; driving checks need a passenger.

## Car checklist

1. Cold start from the menu: the page opens and the overlay appears .
2. Identification: status shows the DDE identity, not "DDE sin identificar".
3. Live values on every page against INPA or ISTA, at idle and under load.
4. Close; no write service ever appears in the trace.
5. Back and Menu leave cleanly; PDC takes over and gives the screen back.
6. Language: Spanish and English, and switching while open.
7. CSV logging and export to USB.
8. 30 minutes, stable.

## Known open points

- Concurrency with BMW's own use of MOIP testers F7 and FA.
- Scales of the signals read from `MESSWERTETAB` (injection, soot, ash, pedal, corrections) are derived from the PRG table and untested against a reference tool.
