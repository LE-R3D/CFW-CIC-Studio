# Architecture

## Boundaries

This is CIC Studio S2, an adaptation of Live Monitor 0.9.1 with an identity of its own (`cic-studio-s2`), so both can be installed.
Each has its settings, logs and screens in its own folder and reads the car only while one of its views is in front or its CSV log runs.

It is an isolated CFW app (`type=app`, one `app.so`, framework ABI 7) in the **Vehicle information** section. CFW runs
it in a process of its own and gives it everything it uses: the BMW lists, keys, LVGL screen, files, a background job and the
car. It links no library and uses no QNX header. There is no link with Android Auto.

| Part | Thread | Contains |
|---|---|---|
| `src/main.c` | app | entry menu, BMW pages, graphic view, engine session |
| `src/bmw.c`, `src/ui.c` | app | rows of the BMW lists; LVGL pages |
| `src/client.c` | app | applies the messages of the collector and sends commands |
| `src/screens.c` | app | reads and checks the screens file; no files, no LVGL |
| `src/screens_ui.h` | app | draws the pages of that file, part of `src/ui.c` |
| `src/studio_*.h` | app | S1 styles and numerals of the pages of the user, part of `src/ui.c` and `src/screens.c` |
| `src/s2_draw.h`, `src/s2_nav.h`, `src/s2_read.h` | app | logos, panels, reuse of the page between changes, reading of their lines |
| `src/s2_state.h`, `src/performance.h` | app | state of the xDrive panel; timing from the speed of the CIC |
| `src/s2_vehicle.h` | job | xDrive reads of `profiles/s2/xdrive.profile` and `xdrive-e.profile` |
| `src/place.c` | both | position and speed: from CFW to a message, and from it to the log |
| `src/link.c` | both | the two message queues |
| `src/collector.c` | job | profile, ECU jobs, CSV log |
| `src/transport.c`, `src/car.c` | job | read-only gate; requests to CFW's shared diagnosis service |
| `src/storage.c` | both | settings (app), CSV logs and export (job) |

## Lifecycle

- The entry opens the menu of views. Nothing is sent to the car until a view opens.
- The first view starts the collector as a CFW job. Both views share one model, so changing from one to the other keeps the values.
- While no view is in front (menu, camera, PDC, another BMW page) nothing is read, except a CSV log in progress. After ten
  minutes the collector ends, or after 20 s if no ECU is identified; the next view starts it again. Until then it holds the ECU
  identified and sends no request.
- When another screen covers the graphic view and the user then comes back to the list, the view opens again on its page. After Back it does not.
- Back leaves the graphic view and returns to the menu. The screen belongs to CFW, which takes it away for the camera and PDC.
- If the app fails, CFW ends its process and gives the screen back. The BMW interface is not affected.

## BMW lists

The rows below **Start CIC Studio** open the list screen of CFW (`cfw_hmi_screen`).

- `src/bmw.c` turns the model into rows and applies a press. It makes no CFW call and does no I/O.
- `src/main.c` builds the rows every 500 ms and sends them only when they differ from the painted ones.
- A press refers to the rows that were painted, not to the current ones.
- `settings.ini` is written by the app thread when a setting changes.

## Messages

The app thread and the collector share no data. They exchange ASCII messages under 192 bytes through two queues of 64 in
memory, one per direction (`src/link.c`). A full queue refuses the message; nobody waits.

Protocol version `N57/1`:

```text
N57/1 S <signal_id> <value_base_units> <monotonic_ms_u32> <source>
N57/1 X <signal_id>
N57/1 P <rpm> <torque> <timestamp> <source>
N57/1 T <status>
N57/1 I <identification_hex>
N57/1 PAGE <page> <needed_mask_hex64> <bank>
N57/1 CAP <available_mask_hex64> <bank> <identity>
N57/1 POS <lat_2^32> <lon_2^32>
N57/1 SPEED <km_h>
N57/1 DRV <valid_mask> <icm_id> <vtg_id> <mode> <target_nm> <protection> <ms> <ms> <ms>
N57/1 C <id> LOG <0|1>
N57/1 C <id> EXPORT
N57/1 A <id>
```

- Both sides use the monotonic clock of CFW with u32 subtraction, so wrap-around is safe.
- `DEMO` samples are rejected in real mode and vice versa. NaN, infinity, impossible ranges, long
  fields, embedded NUL and extra fields are rejected.
- `P` carries RPM and torque from the same ECU answer. Both values are validated before the model
  changes, so estimated power is always computed from one acquisition.
- `POS` and `SPEED` go to the collector only while the CSV log is on. The log writes them while they are under 5 s old.
- A page of the user is announced as the Engine page, with the mask of its own signals.
- `X` tells that a sample was lost: the value is unavailable at once. No extension may use that letter.
- `DRV` belongs to S2: state of the xDrive panel, sent after each of its reads. Bits 0 to 2 of the mask say which of mode, target
  and protection are valid; the three times are when each was read. With an E series transfer case the ICM index is 0, the one of the VTG has 16 bits,
  mode is the torque of the front axle in Nm and protection is fault × 8 + state of the clutch. A VTG index of `S2_NONE` says that no unit answers.
- Bit 62 of the mask of `PAGE` (`S2_WATCH`) is not a signal: it says that the xDrive panel is in front. The collector takes it off
  before it plans the engine reads. Signals use bits 0 to 36.
- Snapshots use a persistent cursor and repair values, metadata and results after a full queue.
- Commands are retried until `A` (ACK) and de-duplicated by id, so side effects such as export are not
  repeated. The visible page is re-announced periodically.

## Data model

35 signals for the screen (`enum N57Signal` in `include/n57/core.h`): 26 diesel and common values, 6 petrol values
(ignition advance, lambda bank 1 and 2, throttle, wastegate duty, low-pressure fuel; many diesels give lambda bank 1 too), two derived
values (relative boost, estimated power) and battery voltage, number 36. 34 and 35 are for the CSV log only. Signal sets travel as 64-bit masks (`N57Mask`). Each signal has
a range and a time-to-live. A sample
is `VALID`, `MISSING` or `REJECTED`; a value older than its TTL is shown as unavailable. Relative boost
is absolute manifold pressure minus barometric pressure; estimated power derives from RPM and torque
with the same timestamp and source. History keeps 301 points (five minutes at 1 Hz) for the charts.

## Scheduling

The collector keeps one request in flight and **reads only what is on screen**. The view sends the page and a
mask of the signals it needs (`n57_needed`): the cards of the visible page, the three chart favorites, the signals
behind any personal alert limit that is set, and the inputs of derived values (boost needs manifold and barometric
pressure, power needs RPM and torque). Settings requests nothing. A job none of whose signals is needed
is skipped. With the CSV log on, every signal is read so the log is complete. Fast values are read
every 100 ms (engine speed and torque without a pause while a rev bar is in front, bit 61 of the mask of `PAGE`), temperatures every second and DPF values every 5 s; due jobs run back to back. One query
has a global 2 s deadline and at most 32 frames of 512 bytes. Repeated loss forces a re-identification
before the next job.

### xDrive panel

`profiles/s2/xdrive.profile` declares every request, the diagnosis indexes that are accepted and the size, quality and range of
each reply. `tools/s2_profile.py` turns it into the table of the app and refuses anything but service 22; a test keeps both equal.
`profiles/s2/xdrive-e.profile` does the same for the KWP transfer cases of the E series, where `1A 80`, `21 01`, `21 08` and `21 09` are accepted too.
The app sends them through `N57Session`, so `n57_request_allowed()` checks them again, as it does with the engine reads.

- They are read only while the panel is in front, the main engine ECU is identified and its bank is selected.
- The first request goes out 400 ms after the panel opens. Then there is at most one every 450 ms, with a limit of 350 ms.
- ICM and VTG identify themselves first (`22 F1 50`). An unknown index of the VTG, or two failures, rests that unit for 60 s. Any index of
  the ICM is taken: only the size and the range of `22 DC12` are checked.
- The mode of the ICM is read again after 0.9 s, the values of the VTG after 2.4 s; a value disappears from the panel after 8 s.
- The E series transfer case (0x19, `1A 80`) is asked only while neither the ICM nor the VTG of an F series car has ever answered. No answer
  or an unknown index rests it for 60 s, and a value that it refuses twice rests for 60 s on its own. Once it is known, the F series requests stop.

## Performances

The last row of the menu opens a BMW list with times and accelerations worked out from the speed that CFW gives (data 231). It asks
nothing of the car, keeps nothing after the app ends, and stops counting while it is not in front.

## Languages

`n57_language()` tells the one in use: `N57Model.tongue`, chosen in Settings, or the one of the CIC (`cic`) while that is 0. There are eight, in the
order of the enum of `src/text.h`, which has the texts of the lists, settings and messages; `src/s2_words.h` has the names of the values and of the
panels, and `src/main.c` those of Performances. The Spanish text is the key in the code. The numbers of `mmi.language` are the ones that
josemalm32/bmw-cic-androidauto confirms: 1 German, 4 Spanish, 5 Italian, 6 French, 7 and 8 Dutch, 17 Portuguese, 18 Polish; any other one is English.
The LVGL fonts have no accents, so a page without a theme shows the texts without them. Titles written by the user are not changed.
`tests/test_languages.c` checks that every text can be written and that Settings fits.

## Rendering

The app draws on the LVGL display of CFW, which has the size of the CIC overlay (1280x480 or 800x480).

- **Refresh period**: the LVGL refresh timer runs every 33 ms (at most 30 frames per second) and widgets
  are updated at the same rate. The frame rate reached on the CIC is in the `perf:` log line.
- **Direct mode**: LVGL draws straight into the frame that CFW presents, without an intermediate buffer or copy.
- **Partial repaint**: pages are rebuilt only when their content changes (page, layout, units, language,
  ECU). Values, needles, shift lights and bars repaint only their own area.
- **Gliding needles**: gauge needles ease toward each new sample every frame. When the average frame
  takes longer than 40 ms they switch to jumping to each sample, and glide again below 25 ms.
- **Flat fills**: panels use solid colours; captions, values and accents are plain text and rectangles.
- A `switch:` line tells how long the graphic view was away and how long CFW, the first picture and the first value took.
- Every five seconds the app logs `perf: fps draw max kpx easing` to the CFW plugin log.

The Driving page has four layouts (`N57_LAYOUTS`): gauges, digital, bars and minimal. Up/down on the
Driving page or the Settings row switch them; the choice is stored in `settings.ini` (version 3). `n57_drive_signals()` picks up to six
signals the engine has, for the layouts and for the reads.

## Screens of the user

`N57Model.screens` points to the accepted file, or is NULL. Graphic pages are numbered from `N57_PAGES` and lists from
`N57_USER_LIST`, so the standard pages keep their numbers and their code. `N57Model.set` tells which file that is: 0
`screens-default.txt`, 1 `screens.txt`, 2 `screens-2.txt`. Each one is read from `CFW_DATA` if it was imported, else from the package;
`N57Model.imported` has a bit for each imported one. The import
parses every file on the drive before it replaces a copy in `CFW_DATA`. One value per second of every signal is kept while the graphic view is open, for the charts of these pages.

## Web

`web/` is a static site without a build step: the screen editor, the CSV analyzer and a home page.

- `web/wasm/` is `ui.c`, `screens.c` and `core.c` with the pinned LVGL, built with Emscripten by `tools/build_web.py`.
  `build.json` has the hash of the sources, and a test fails when they no longer match.
- `src/s2_theme.h` draws the pages of a file with a theme. Its log lines `theme: page= painted= ms= kB=` tell how long each page took to
  prepare and the memory held.
- `tools/build_web.py` also hashes the headers of S2, so a change of the panels asks for a new build.
- `web/editor.html` is the editor of Live Monitor 0.9.1, unchanged: it drops the lines of S1 and S2 when it saves. Use CIC Studio.
- Another test draws the same pages here and in WebAssembly and compares every pixel.
- The editor reads and writes the file in JavaScript, but only the C parser decides whether it is valid.
- The analyzer reads the files in a Worker. Its content policy allows no connection except the map tiles.

## Failure behaviour

| Event | Result |
|---|---|
| Group of values refused, or unanswered twice | Session kept; half as many values per request while this ECU answers |
| Value out of range | Only that value is discarded |
| Reply missed | Session kept; the shared service has the ECU identify itself before the next read, which discards late replies |
| Another app defined the block of values | The block is defined again, no wrong value is shown |
| Shared diagnosis service missing | No value is read; the status says that the service is not available |
| ECU silent | Asked every 2 s for a minute, then every 5, 10 and 30 s; at once after a key or when a view opens |
| Link lost or three failed reads in a row | Session closed, ECU identified again before the next job; the last values stay until they expire |
| Preparation step of a job fails | The read is not sent |
| Screens file with an error | Nothing changes; Settings shows the line and the reason |
| Position or speed missing or not understood | Its rows are left out of the log |
| ICM or VTG unknown or silent | Its rows show `--`; that unit is not asked again for 60 s. If none of them answers, F or E series, the panel says so |
| Profile unverified or identity mismatch | No engine value is read |
| App fails or stops answering | CFW ends its process and gives the screen back |

## Dependency on CFW

Generic code and its tests live in `cic-plugin-framework`. This repository pins one revision of the
public SDK in `dependencies.lock.json` and holds no submodule or patch of the framework; the shared diagnosis service in
`third_party/cfw-diag` is a pinned copy for the tests. Without a
compatible CFW the app does not open. The build reads only the public headers.

CFW provides LVGL, the screen and every service of the app. The build rejects an `app.so` that asks for a library or for a
function outside the ones CFW gives.

The app changes nothing in flash and nothing in Android Auto.
