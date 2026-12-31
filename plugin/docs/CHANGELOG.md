# Changelog

## Not released · experimental: battery voltage and diesel lambda

Not tried in a car. The reads come from josemalm32's Live Monitor 0.9.7.

- **Battery voltage** (`battery`, number 36) in 84 of the 85 engine profiles: Engine page, menu, pages and lists of the user, charts and CSV log.
- **Lambda on 26 diesels** (`lambda1`): the sensor before the particulate filter. A diesel runs lean, so its usual range is 0 to 5.
- Asked only while a page shows them or the CSV log runs. Up to 32 reads per profile instead of 28.
- Fixed: the signals of an engine went through 32 bits, which would have hidden battery.
- The editor has both, in its previews too. A file with `battery` is turned down by 0.9.22 and older.

## 0.9.22 · experimental

- **The first row of the menu is now "Start CIC Studio"**, in the eight languages, in place of "Graphic view" with the name of the theme and a code.
- The code of the screens file moved to Settings, after the configuration in use. It is still the one of the editor, to tell which file the car took.
- The last row of Settings, opened from the menu, is the version of the app.
- Guides: CFW 0.12.5, installed over the version that is there; the engine running or a stable supply; a stick that the CIC takes a while to see.

## 0.9.21 · trial, not released

Installed in the development car. The E series reads have not been tried in a car.

- **xDrive panel on E series cars.** The three transfer cases of cic-xdrive are read: index 0950 (E90, E91 and E92), 0D60 (E70 and E71) and 1230
  (X1 E84 and X5 E70 40d). They answer KWP at 0x19 and have no ICM mode, so the panel shows the torque of the front axle, its target and the state of
  the clutch. Only reads: `1A 80`, then `21 01`, `21 08` and `21 09`, or `22 4002`, `22 4003` and `22 4004`.
- They are asked only when neither the ICM nor the VTG of an F series car has ever answered. An F series car gets the same requests and shows the same
  panel as with 0.9.20.
- When no unit answers, the panel says "No xDrive unit answers" instead of showing only dashes. An index that is not in the list is shown.
- Works with CFW 0.12.0 and 0.12.5.

## CFW-CIC-USB-CHECK 1.2 · experimental

- The check stick is now called CFW-CIC-USB-CHECK, also the ZIP.
- Fixed: 1.1 said "not compatible" in the test car, where CFW works. It took the missing file `/usr/Hmi/bin/HmiMain` as proof that the head unit is not
  a CIC HIGH, but a script cannot see that file in every CIC. The stick no longer looks at HmiMain at all: its version is for the user to check, like
  `REMOTE_HMI`, and the report and the guides say so.
- The version of CFW is also found when its log is not there, and the report has no empty line where the CIC gives no date.

## Check stick 1.1 · experimental

- Fixed: 1.0 did nothing in the car, without a trace on the stick. Its script had a function called `stop`, which the ksh of the CIC (pdksh) refuses
  because it is one of its aliases; the shell used for the tests accepts it. The whole script was turned down before its first line.
- The stick now writes `VERIFICATION/JOURNAL.TXT` before anything else, with the errors of the shell, so that a silent stop can be told from a
  stick that the CIC did not read.
- The tests run with pdksh 5.2.14.

## Check stick 1.0 · experimental

A USB stick of its own (`outils/cle-verification`), next to the app, whose version does not change.

- It tells whether CFW and CIC Studio can be installed, and installs nothing: it reads the CIC and only writes to the stick and to RAM.
- It checks the build of the CIC, the flash, the hard disk, the numbers of the other plugins and, with the installer screen of CFW, drawing over
  the BMW screen. The answer is compatible, to confirm or not compatible as it is, with the reasons, in French and English.
- The CIC restarts only when the report was read back from the stick without a difference, once for each result.
- It does not check `REMOTE_HMI` or the engine ECU.

## 0.9.20 · experimental

- **Three screens, all of them of the user.** Settings > Screens always has the same three entries, Default, Screen 1 and Screen 2, in place of M Sport
  blue, M Sport amber and the imported ones. Each has its file, `screens-default.txt`, `screens.txt` and `screens-2.txt`, with the same name in the
  package and in `CFW_DATA/cic-studio-s2`. The imported one takes the place of the one of the app, so the two models can be changed too. One import takes
  the files that are there, after checking all of them, and stays on the entry in use.
- Coming from an earlier version nothing is lost: M Sport blue is Default, M Sport amber is Screen 2, and the imported files stay Screen 1 and Screen 2.
  Who had imported a second screen in 0.9.19 finds M Sport amber in the editor, under Modèles.
- **Editor: Par défaut, Écran 1 and Écran 2**, always open, each with its pages, lists, theme and undo. One export writes the three files; each one can be
  left out. Modèles copies one screen into another. A project of 0.9.18 or 0.9.19 stays where it was.

## 0.9.19 · experimental

- **Two screens of the user.** Import screens from USB takes `screens.txt` and `screens-2.txt` in one go and keeps both; Settings > Screens goes
  between M Sport blue, M Sport amber, Screen 1 and Screen 2. Before, only `screens.txt` was read and an own `screens-2.txt` meant changing the package.
  Both files are checked before either is kept, and a note names the second one if the error is there. With only one on the drive the other
  screen stays. "Back to the standard screens" deletes both. "Screens: imported" is now called Screen 1. An earlier version reads the same data
  folder and ignores the second file.
- **Editor: Écran 1 and Écran 2.** One project holds both, each with its pages, lists, theme and undo; the alerts are common, as in the car. The second
  one starts from M Sport amber, a copy of the first, an empty page or a file. One export writes both files, or one of them; Live Monitor gets the
  one that is chosen, as `screens.txt`. The export tells when the drive still has a file of an earlier one.
- **Editor: import** of a ZIP with both files, also of the ZIP of the app itself, opens the two screens. The tab « Écrans » is now called « Pages ».

## 0.9.18 · experimental

- **Language, in Settings.** Automatic, which follows the CIC as before, or one of eight: English, Español, Français, Deutsch, Italiano, Nederlands,
  Português, Polski. The last five are new for the whole app, and automatic now uses them too: a CIC in German no longer shows English. In the BMW
  list the row opens the list of languages; in the graphic view each press goes to the next one. The change is seen at once and kept for the next
  start (`settings.ini` has version 7 only with a language of its own). Names and titles written by the user, or in the supplied screens, are
  not translated.
- The theme font has the Polish letters. Pages without a theme show every language without accents, German with ae, oe, ue and ss.
- **`receipt.json`** says `TESTED_IN_DEVELOPMENT_VEHICLE` and no longer that nothing was tried in a car, with that car and head unit, the last version
  driven in it and whether it is the one of the package (`packaging/vehicle.json`). Nothing in CFW reads that file.
- Fixed: the filtered and the uncorrected pressure drop of the DPF were half translated.

- **No useless wait on coming back.** The log of the car with 0.9.17: after more than 15 s away CFW has closed the session of the car, and the first
  picture waited 0.3 s for values that came later. It now waits only after a shorter absence.
- `switch:` lines: `picture_ms` no longer counts `wait_ms` twice, and `read_ms` is the time from the first question to the first value.
- `perf:` lines: `update` is the part of `draw` that the app takes to prepare the page, next to `render`; the first `render` after a line was wrong.

## 0.9.17 · experimental

- **The first picture has its values.** Coming back to the graphic view, the values used to appear with the second picture, about
  half a second later in the car. Now they are read while CFW still opens the screen. When it opens
  at once, as after a camera, the first picture waits for them: 0.3 s at the most.
- `switch:` lines: `picture_ms` and `value_ms` now say when the picture had been sent. CFW rests 0.3 s at the most after a frame, not as long as it
  took, so 0.9.15 and 0.9.16 gave too little for a long first picture (its true time is about their `value_ms` less 300). New: `wait_ms`.
- `perf:` lines: the page, and `render`, the part of `draw` that LVGL takes. `draw` is right above 300 ms too.

## 0.9.16 · experimental

- **The curves of a chart can be made bigger inside it** (`#L3H`): the part of the height that they fill, 30 to 95 %, and the thickness of their
  line, 1 to 8 pixels. The chart keeps its place on the page. Without the line a chart looks as before, and older versions ignore it.
- **Editor**: two sliders for it in the properties of a chart, « Hauteur des courbes » and « Épaisseur du trait », and « Taille d’origine » to go
  back. The export for Live Monitor leaves the line out.

## 0.9.15 · experimental

- **Original emblems.** The M and ALPINA logos of the supplied screens, tests and editor templates are replaced by drawings made for this
  project (`tools/emblems.py`), with the text "CIC Sport" or "ALTITUDE". Screens that a user imported before are not touched.
- **`dde.profile` is gone** from the app and the repository: it held the identification answer of one real ECU, and only served that car.
  Live Monitor dropped it in 0.9.4. The 85 built-in profiles are the same.
- The package contains `LICENSE.md` and `NOTICE.md`.
- **Faster switching from Android Auto, the map or a BMW menu.** Once the ECU is identified, the session is held for ten minutes away
  from the pages instead of 20 s: coming back no longer identifies the ECU again nor paints the page twice. No request is sent to the car in the
  meantime unless the CSV log is on, so CFW still gives its own session back after 15 s. An ECU that does not answer is let go after 20 s, as before.
  In the SH4 simulation, 25 s away: values after about 40 ms and not 400, and 146 ms of processor in the first 4 s and not 514.
- **The graphic view opens again by itself**, on the page it had, when the user comes back to CIC Studio after another screen covered it.
  After BACK the list stays, as before.
- **`switch:` lines in the log** (Settings > CFW > Logging): seconds away, time CFW took to open the screen (`cfw_ms`, only when the app asked
  for it), until the first picture was sent (`picture_ms`) and until the first value (`value_ms`), and whether the session was kept.
- Charts show a gap for the time in which another screen was in front.
- **Editor: the export is for one app.** Exporter USB asks whether it is for CIC Studio or Live Monitor and writes only that folder; before, it
  always wrote a `screens.txt` for both. Choosing the folder of the other app on the stick is refused.
- **Editor: Arabic and Persian digits** in names are no longer reversed (٢٤ was drawn as ٤٢).

## 0.9.14 · experimental

After a second drive, with 0.9.13.

- **The rev bar warns before the red zone.** It goes by where the engine speed will be 0.4 s later, when it rises by more than 200 rpm a
  second; Settings > Rev warning: 0 to 0.8 s. Shift lights flash as a whole, five times a second, and begin at once; before, they went out
  by a clock of their own. With a rev bar in front the ECU is asked for engine speed without a pause. In the test the bar changes 320 ms
  before the red zone and not 200 ms after it. `settings.ini` has version 6 only with a lead other than 0.4 s.
- **State of the DSC** now comes from the ICM (`22 DC12`): ON, DTC (traction or Sport+), OFF. What was shown was `22 DBE1` of the DSC, which
  tells whether the xDrive clutch is in use and stays 1 whatever the button does. The DSC is no longer asked for anything.
- **Protection** is called VTG protection: it is the one of the transfer case against heat and has nothing to do with the DSC.

## 0.9.13 · experimental

After a first drive with 0.9.12.

- **Needles** go at an even speed from one value of the ECU to the next (`glide()` in `src/ui.c`), in every kind of dial. Before, they ran
  most of the way at once, waited, and jumped the last degree. In the test, with a value each 162 ms, the speed of the needle varies by
  5 % and not by 49 %; it is about 80 ms further behind the engine. New values also reach the view at once, up to 82 ms before, and the
  needles go on gliding down to about 15 pictures a second.
- **Charts have scales** (`#L3C`): seconds shown, size of the numbers, and for each curve the usual scale, one that follows the values or
  one of the user. Curves of the same unit share it. Without the line a chart is drawn as before. The charts of M Sport blue and amber
  now show two minutes with scales that follow the values.

## 0.9.12 · experimental

- **Two sets of screens come with the app**, M Sport blue (`screens.txt`, the first one shown) and M Sport amber (`screens-2.txt`), instead of
  the Carbone cockpit. **Settings > Screens** changes between them and the imported file, if there is one, at once and also from the
  graphic view. The choice is kept in `screens-set.txt`; the imported file and the personal warnings stay as they are. After an
  update, an imported file goes on being the one in use. "Back to the standard screens" is only offered while there is an imported file.
- **The rev bar blinks in the red zone**, about three times a second: shift lights and bars of `rpm`, with a theme, a `#CIC1` style or
  neither, and the bar of the Driving page. The red zone starts at `z2`; without zones, at 86 % of the scale with a theme and at 85 %
  otherwise, where the red cells start. Only the bar is drawn again.

## 0.9.11 · experimental

Less work for the CIC. The pages look the same, pixel by pixel. Instructions a second in the SH4 simulation, with moving needles:

- **Built for speed** (`-O2` and not the `-Os` of the SDK): the Sport page of Carbone goes from 81 to 52 million, at about the same pictures a second.
- **Dials without a theme** keep their face once drawn (`src/face.h`): from 258 million at 20 pictures a second to 44 at 42. It takes
  four bytes per pixel of each dial; without that memory they are drawn as before.
- **Smoothness**, in Settings: maximum, as before, or about 30 pictures a second (37 million on the same Sport page). Kept in
  `settings.ini`, version 5 only when it is on.
- **A silent ECU** is asked every 2 s for a minute, then every 5, 10 and at last 30 s. A key or opening a view asks at once.
- **CSV log** written every 5 s and not every second. Closing it or exporting writes what waits; a power cut may lose 5 s.

## 0.9.10 · experimental

- **Seven more drawings** for the ring of a dial and for a bar or the shift lights: blocks, ribbon, twin lines, thin lines, beads, crescent
  and slanted. Each element has its own (`#L3D`), with a theme or with a `#CIC1` style. Without that line everything is drawn as before.

## 0.9.9 · experimental

- **Lists in any alphabet**: a list with a title or a name that BMW's font may lack (anything beyond the Latin letters of Europe) opens on
  the whole screen, drawn by the app in the look of the pages. The wheel moves, a press shows the maximums, BACK returns to the menu, which
  shows the Latin title. The other lists are BMW rows, as before.

## 0.9.8 · experimental

- **Names of the user** for every element, curve, panel row, page and value of a list, in any alphabet. The file carries the drawing of
  the characters that the fonts of the module lack: Cyrillic, Arabic (joined, right to left), Chinese, Japanese and so on. The rows of the
  BMW lists are painted by the CIC with its own font.
- **Sizes** of the value, the name and the unit, each from 40 to 250 percent. What would leave the element is made smaller.
- **xDrive panel**: the actual torque of the front axle (22 4003) is no longer asked nor shown. DSC state, front target and protection stay;
  they are looked for faster just after the panel is opened.
- **Smoother needles**: when a picture takes 12 ms or less (6 before), the next one comes at the next turn of CFW and not every other
  turn. With moving needles the SH4 simulation goes from about 11 to about 20 pictures a second, 21 percent of the time busy instead of 18.
- The theme has the capitals and the accents of Latin-1. A file may have 98,304 bytes, 16,384 without the drawn characters.

## 0.9.7 · experimental

First version after a try on a car (F11, DDE 7.31).

- **Cylinders 5 and 6** of the injector corrections are read on D73N57E0, D70BX7A0, D72N47A0 and D75BX7A0. Those definitions serve engines
  of four and of six cylinders, and the generator had left them out for all. The requests (22 5595, 22 5596) and the scale are those of
  D73N57A0, whose first four are the same. The N47 engines still show four.
- **Timing page**: the speed that a CIC sends has eight bytes, the number of the model and the value, as in josemalm32/cic-xdrive. It was
  read as text or refused, so nothing was ever timed. A speed that is reported only when it changes is taken as steady in between. The
  timing goes on while any graphic page is in front.
- **xDrive panel**: DSC 0F1060, the one of the F10 and F11, is read (cic-xdrive 0.8.3). When a unit is not in the list or does not answer,
  the foot of the panel shows the diagnosis index of both, and the log says why.
- **Torque and power below zero**, when the car drives the engine: a charge zone before zero, the whole dial in the colour of the charge,
  the minus sign, or zero. Two bits more for the colour. All in the needle byte of the theme; 0 is the charge zone.
- **Smoother**: the pages are painted ahead one element, or one band of it, per frame. In the SH4 simulation the longest wait goes from
  107-247 ms per page to 11-21 ms, with the same pixels. Needles move by time and not by frame, only the rows near them are looked at,
  and a picture is drawn in the same turn as its values.
- Accents and the font of the theme in Settings and in the usual pages. Tyres and frames of the driveline are lighter.

## 0.9.6 · experimental

- **The xDrive panel shows the driveline** instead of a car: chassis, engine, gearbox and axles from above, from a 3D model
  (`tools/drive`). xDrive or sDrive, and four cylinders, six in line or V8, chosen by one byte of the theme.
- The front axle values can be left out with xDrive. With sDrive they are not shown, nor is the protection of the transfer case.
- Files of earlier versions, with the touring or the saloon, show xDrive with six cylinders.

## 0.9.5 · experimental

- **An element can depart from the theme**: one `#L3E` line after it gives its own colours, rim, ring, glow, needle, sizes, capitals and
  frame. Elements without the line look as before, pixel by pixel. Earlier versions and Live Monitor read the line as a comment.
- Web preview: `live_level` puts every value of a page at one part of its scale.

## 0.9.4 · experimental

- The app is now called **CIC Studio**, without S2 or a version, in the menus of the CIC and in the first row of its list. The id and the
  folders stay `cic-studio-s2`: it updates the earlier versions and keeps their settings, screens and logs.

## 0.9.3 · experimental

- The app starts on hosts that offer only the widgets Live Monitor uses, such as the Virtual BMW CIC HIGH Emulator. The drawing calls are
  optional imports (`include/n57/host.h`); without them the themes are made of meters, boxes and labels (`src/s2_plain.h`), with the same
  layout. With CFW 0.12.0 nothing changes: the pages are painted as before, pixel by pixel.

## 0.9.2 · experimental

- **The Carbone cockpit comes with the app** (`screens.txt` next to `app.so`) and is shown when no screens file was imported. "Back to the
  standard screens" returns to it. An imported file still wins and is kept on update.
- The version is numbers only: the CFW 0.12.0 USB installer never updates between versions with letters, such as 0.9.1-s2.1 and 0.9.1-s2.2.
  From one of those the update is asked for once in Settings > CFW > Manage; later ones are taken by the installer.

## 0.9.1-s2.2 · experimental

- **Three themes**, Carbone, Horizon and Nuit, chosen by one line of the screens file (`#L3T`): backdrop, dials, bars, curves, panels,
  tabs and Settings. Colours, ring, glow, rim, needle and car are parameters. Barlow font (OFL) with accents.
- **Built not to slow the CIC down**: the decoration of a page is painted once into memory. After that only needles, bars and digits that
  changed are copied over it, and two pages with the same dials keep them on the screen. The next pages are prepared while the wheel is
  still, the dials a few rows at a time. Above 16 MB of decorations pages are painted when they are opened. If memory runs out the usual
  drawing is used.
- **Night mode** in Settings, in the graphic view and in the BMW list. `settings.ini` only changes version when it is on.
- `#L3N`: a night look of one's own.
- Web preview with themes, night, painted area and memory, and made-up values for the xDrive and timing panels.

## 0.9.1-s2.1 · experimental

- **Own identity**: `cic-studio-s2`, "CIC Studio S2". It no longer takes the place of the official Live Monitor, whose updates would
  have replaced it. Screens are imported from `CFW_DATA/cic-studio-s2/screens.txt`. Settings, screens and logs of 0.9.1-s2 stay with
  `n57-monitor`: export the logs first, import the screens again, then update Live Monitor with its official package or uninstall it.
- **Message `X` given back** to the lost samples of Live Monitor. The xDrive panel uses `DRV`. Before, a value the ECU stopped giving
  stayed on screen until it expired, up to 45 s.
- **xDrive reads in a profile**, `profiles/s2/xdrive.profile`, through the same session and read-only gate as the engine. Same
  requests, same pace.
- **French**, new, for the whole app, and English and Spanish for the panels, captions and Performances, which were always in French.
- Web preview built again with the panels, and all the web tests in `tests/verify_s2.sh`.

## 0.9.1-s2 · experimental

- Preserve the configured first page when a fresh graphic session starts. Label the app and active file independently.
- Decode #L2 assets without a network or filesystem image loader. Render eight panels from local state.
- Request changed masks on the next tick. Retain common widgets, switch only changed tabs and use a full rebuild for unrelated complex pages.
- Sample the speed input only while Performances or Chronos is active for timing. No timing persistence is implied. Existing CSV logging remains independent.
- Read whitelisted DSC/VTG status only from the foreground xDrive panel on a compatible primary engine session. Keep all write and fault operations out of the reader.

## 0.9.1-s1 · Experimental Studio extension

- Bounded per-widget styling encoded in optional comments. Legacy widgets use the existing renderer.
- Fixed dial caches and two embedded numerical fonts. Local invalidation of the old and new pointers and changed segments.
- Native Performances list with passive speed estimates, last and best attempts, signed peaks, interruption handling and stationary two-step reset.
- Host-only rendering, parser and navigation tests, plus portable Linux build fixes for tests. The framework, SDK, diagnostic requests and transport remain unchanged.

Versions follow `N57_VERSION` in `include/n57/core.h`.

## 0.9.1 - Without fault codes

- The Diagnostics page and the fault code list are gone, in both views and in the screen editor. BMW Diagnostics reads the fault
  codes of every control unit, the engine included.
- Settings shows which engine ECU was found, next to the choice of ECU.
- When the ECU stops answering the app shows Settings, and goes back to the first page as soon as it answers again.

## 0.9.0 - Your own screens

- The pages of the graphic view and the BMW lists can be designed in a web editor and imported from the USB drive with
  **Settings > Import screens from USB**. **Back to the standard screens** undoes it. Without a file nothing changes.
- The CSV log also has the position and speed of the car (`lat`, `lon` and `speed` rows).
- A CSV analyzer in the browser: charts, map, acceleration runs and a report. The files are not uploaded.

## 0.8.0 - Isolated app

- The app runs in a process of its own and no part of it is loaded in the BMW interface. A failure of the app no longer restarts
  the CIC. The renderer, the collector and the overlay recovery are now one `app.so` that CFW starts and watches.
- It is built with a free SH4 GCC and the CFW SDK, without the QNX SDK. LVGL is the one of CFW.
- The BMW pages and the graphic view share the values: changing from one to the other does not identify the engine again.
- **Export logs to USB** writes to `CFW_DATA/n57-monitor/` on the stick. Logs of earlier versions stay in
  `data/n57-monitor/logs/` of CFW and the app does not see them: export them before updating.
- Needs CFW 0.12.0.

## 0.7.2 - Intake pressure on the F-series N52

- N52 of the F series (MSV90): the intake pressure is read from the manifold sensor (`4202`). Before, the app asked for the
  pressure before the throttle (`4205`), which belongs to turbo engines, and the value stayed blank. Relative boost, which
  derives from it, was blank too.

## 0.7.1 - Blank values on F-series petrol engines

- A value that the ECU does not give through the dynamic block F303 is read directly (`22 <did>`). Before, only the opposite
  was tried and the value was turned off. It affects boost, manifold and atmospheric pressure, oil, ignition, lambda and
  throttle on Bosch petrol ECUs such as MEVD17, MSD87, MSV90, N55, S55, N63TU and S63TU.
- The CSV log says why a value is missing: `error` rows with the answer of the ECU and the request.

## 0.7.0 - The pages as BMW lists

- The entry opens a menu: **Graphic view** is the full-screen monitor of before. **Driving**, **Engine**, **DPF** or
  **Petrol**, **Fault codes** and **Settings** open the same data as normal lists of the CIC, without an overlay.
- The values refresh twice per second and the cursor stays where it is. Pressing a value shows the session peaks.
- Fault codes are read from the list; pressing one shows its conditions. Long lists are split in parts.
- Settings uses the check marks of BMW: power unit, personal warnings and their limits, second engine ECU and CSV log.
  They are shared with the graphic view.
- The OPTION key resets the peaks, exports the logs and turns the CSV log on or off.
- Going back to the menu keeps the engine connected for 20 seconds, so the next page opens with its values.
- Needs CFW 0.11.0; the BMW pages appear when CFW offers its list screen.

## 0.6.0 - Shared diagnosis

- The app reads the engine through the shared diagnosis service of CFW instead of a connection of its own, so BMW Alerts and
  BMW Diagnostics can run at the same time without disturbing it. The app on the screen goes first.
- A block of values is cleared, defined and read as one request that no other app can interrupt.
- The service finds the route to the engine and keeps it for the other apps.
- There is a pause of 10 ms between requests to the car. It is not noticeable on the pages; with the CSV log on, which reads
  without rest, fewer values per second are recorded.
- Needs CFW 0.11.0.

## 0.5.10 - RPM and power back, layouts on every engine

- The four Driving layouts work on every engine with a Driving page. They needed RPM, boost, power, torque, oil and
  coolant all at once; without one of them the page fell back to plain cards and changing the layout did nothing.
  Missing signals are replaced by others the engine has (manifold pressure, air flow, intake, throttle, ignition,
  accelerator, rail, exhaust) and the free space is shared out.
- RPM, torque and estimated power appear again when the ECU gives RPM and torque in one reply: the screen ignored that
  message. It affected 24 petrol profiles (MSD80, MSD85, MSD87, MSV80/90, MEVD17, N55, S55, S63) and, since reads are
  grouped, the diesels too.
- Estimated power no longer disappears when RPM and torque are read one after the other: up to 1 s apart is accepted,
  before 0.2 s. With the CSV log on it was never recorded.
- Without boost, the second dial shows coolant or oil temperature.
- N62 TU (`N62_TUE2`): ignition advance and throttle, taken from the reply that was already read. It adds the Petrol
  page. Oil temperature is not read: the ECU only gives it through service 30, which this app does not send.

## 0.5.9 - Several values per request

- The values on screen are read together, up to eight reads per request, so they refresh several times faster. It
  applies to KWP petrol (`2C F0`), UDS (`F303`) and KWP diesel (`2C 10`) engines.
- Each value is read alone once first. One the ECU does not have never joins a group. If the ECU refuses a group or does
  not answer it twice, groups are halved; the log states it as `values per request limited to`.
- A value out of range no longer counts as a connection failure. Three in a row closed the session.

## 0.5.8 - A missed reply does not blank the screen

- A reply that does not arrive in time no longer closes the diagnosis session. Before the next read the ECU is asked
  to identify itself, so a late reply is never taken for another value. The session is reopened after three failed
  reads in a row.
- The last values stay on screen until they expire while the connection is recovered.
- Registry notices of the CIC no longer end or prevent a session.
- The log states why a MOIP session could not be opened or was lost, and the MOST error code.

## 0.5.7 - Values refused or answered without the mode

- UDS diesels of the F series: when the ECU refuses a direct read (`22 <did>`, NRC 31), the same value is read
  through the dynamic block F303. It affects the accelerator, oil, torque, soot, ash and injector corrections.
- A value the ECU does not have is disabled on its own. It no longer closes the session, which made every other
  value blink.
- The answer NRC 31 to clearing a dynamic block that is not defined yet is not an error.
- The log states the diagnosis index of the ECU and the profile chosen.
- KWP petrol engines (MSD80, MSV70, MEVD17 and others that read through `2C F0`): the answer `6C F0`, without the
  mode, is accepted. It was taken as an error, which closed the session and left every value empty.
- The log keeps the raw reply when it does not match the request.

## 0.5.6 - Accelerator at full throttle

- The accelerator shows 100 % at full throttle. The rounded scale gave 100.007 % and the value was discarded, in
  16 engine profiles.
- The log keeps the raw reply of every discarded value.

## 0.5.5 - Stay open while the screen is being sent

- Fixes the app closing with *Service not responding* three to four seconds after opening. The graphics process
  reported only after drawing, and two full screens in a row took longer than the supervisor waited.
- The first screen is drawn once, already in the CIC language.

## 0.5.4 - Fast screen and reliable identification

- Only the areas that changed are sent to the display. Since 0.5.0 the whole screen was sent on every change,
  about one second each time, and it was sent all the time even with nothing new. The CPU load also kept the
  diagnosis service of the CIC from answering.
- The renderer always leaves at least half of the CPU free.
- Identification asks KWP and UDS in one session per diagnosis instance and keeps the instance that answered.
  A lost connection is repeated instead of starting a search of up to 40 s. The status line shows the instance
  being tried, or that the ECU does not answer.
- The log states why a MOIP session could not be opened.

## 0.5.3 - Fix the crash before the ECU is identified

- Fixes the graphics process closing about two seconds after opening the app, on every car, from 0.5.0 to
  0.5.2: the page shown until the ECU is identified had no status label.
- Diagnosis instances are tried in the order the CIC offers them. A CIC without F7 (F10) goes straight to FA,
  for KWP and UDS, and the instance that answered is tried first after a lost connection.

## 0.5.2 - Start on CFW older than the build SDK

- Fixes "Update CFW: missing graphics, keys or focus" on CFW versions before 0.9.1. The module compared the
  host structure with the full size in the build SDK; it now requires only the fields it uses.
- UDS identification also tries the other diagnosis instances the CIC offers after F7, FA and F4.
- The plugin log records the `06/xx` instances of the MOIP registry and every session that cannot be opened.

## 0.5.1 - UDS identification over MOIP

- UDS engine ECUs (F-series, e.g. D73N57E0) are identified over MOIP instead of the local HSFZ router,
  which does not reach the CAN buses. Testers F7, FA and F4 are tried in turn.
- `22 F150` binds the profile. When it gets no answer, `22 F18C` (ECU serial) is requested and logged to
  show whether the route reaches the ECU; the identity stays unverified.
- DDE6 (M57N2, EDC16: D60M57A0/D0, D62M57A0/B0) and D60M47A0, D63MM670/SM670: per-cylinder smooth-running
  quantity correction (`InjVlv_qFBCCyl`, KWP `2C10 177A..177F`, mg/stroke, signed) on the corrections page.
- CSV export: signals 34 (filtered DPF pressure drop, `Exh_pFltPPFltDiff`) and 35 (uncorrected,
  `Exh_pPFltDiff`) in hPa for DDE7.x. Read only while logging; not shown on screen.

## 0.5.0 - Racing look, layouts, petrol engines, faster rendering

**Look**
- Full-screen data: no header. ECU identity lives on the Diagnostics page; a status bar appears above the
  tabs only for alerts, missing data and on Diagnostics.
- Racing style: carbon black, white figures, red highlights and needles, square panels with a coloured
  top edge per value type, captions in capitals.
- Four Driving layouts: gauges, digital with shift lights, bars and minimal. Up/down on the Driving page
  or the Settings row switch them; the choice is saved (settings version 3).
- RPM shift lights: 24 segments filling green, yellow and red.

**Performance**
- LVGL refresh period 33 ms instead of the SDK default 66 ms; widgets updated at the same rate.
- LVGL direct mode: drawing goes straight into the presented frame, no intermediate buffer or copy.
- Flat fills instead of gradients; static LVGL built with `-O2` for SH4.
- Gauge needles glide between samples and repaint only their own area; gliding switches off while the
  average frame takes longer than 40 ms and back on below 25 ms.
- Collector runs due jobs back to back and sleeps only when idle.
- `perf:` line in the plugin log every 5 s (fps, render, present, update, pixels per frame).

**Engines**
- Six petrol values: ignition advance, lambda bank 1 and 2, throttle, wastegate duty, low-pressure fuel.
  Petrol engines show the **Petrol** page in place of DPF.
- 31 petrol profiles regenerated: MSD80/MSD81 (N54, N53) from 10 to 16 values; MSD87, MEVD17, N55, S55,
  N63TU and S63TU also gain oil temperature, manifold and barometric pressure.
- Profile generator reads Bosch UDS DMEs through `STATUS_BLOCK_LESEN` (dynamic block F303).
- KWP ECU selection uses the nearest lower diagnostic index of a known variant, as the EDIABAS group file
  does: N54 MSD80 and MSD81 with newer software are recognised.
- Signal sets are 64-bit masks (`N57Mask`, wire `%llx`); host tests build as C99.

**Build**
- `--sh4 --dev` also packages against a CFW SDK other than the locked revision; the receipt records
  `cfw_sdk: unpinned-development`. The LVGL contract is always enforced.

## 0.4.0 - BMW CIC Live Monitor

- Enable 85 built-in E/F profiles with automatic KWP and UDS selection.
- Add primary and secondary ECU selection in Settings.
- Adapt gauges, alerts, charts and DPF navigation to the selected ECU.
- Keep the CFW identifier and settings directory for upgrades.

- Add a batch EdiabasLib bench and native replay checks for unverified engine profiles.
- Decode B8 length headers on the bench. Validate the single-measurement KWP F0
  definition sequence, response prefixes and width before accepting a profile.

## 0.3.11

- Identify primary DME and DDE variants using BMW Diagnostics in the private build.
- Select verified read profiles by ECU and full identity. Allow direct KWP 22 reads.
- Filter pages, cards, favorites and alerts by available signals. Support explicit DPF absence.
- Add an offline KWP candidate generator. Candidate files remain outside releases.

## 0.3.10: read only what is on screen
- The collector reads only the signals on screen (page cards, chart favorites, alert limits and derived inputs); it
  reads everything only while the CSV log is on. New `N57/1 PAGE <page> <mask>` message and `n57_needed()`.
- SDK pin moved to `398716a` (CFW 0.8.8 runtime plus the diag library changes); LVGL contract and SDK headers unchanged.

## 0.3.9: production package
- LVGL is linked statically into `n57-render`; shared LVGL/UI dependencies are rejected by the verifier.
- Removed reference screens, V850 and node checks, and identification tools from the ZIP.
- SDK pin moved to `590789d`; LVGL contract unchanged.

## 0.3.8: localisation
- Native menu, LVGL pages, states and common faults in Spanish and English.
- Language follows `mmi.language` and is synchronised as `LANG es|en` with READY and ALIVE.

## 0.3.7: D73N57B0 faults
- KWP fault list `18 02 FF FF`; detail `17` limited to the last listed index, with verified profile and
  identity. The answer must be `57 01` with the requested code.
- Regeneration shown in hexadecimal.

## 0.3.6 to 0.3.4
- 0.3.6: values survive lost MOIP replies; KWP fault prefix fixed. `BENCH_RAW` replays a car response through the PRG oracle.
- 0.3.5: the KWP profile also reads `MESSWERTETAB` entries: torque, injection, soot, ash, pedal and cylinder corrections.
- 0.3.4: `dde.profile` is also loaded from the app folder.

## 0.3.3: static LVGL
- The shared LVGL rendered white in the car while the CFW demo (static LVGL) worked. `--static-lvgl` links
  LVGL into the renderer.

## 0.3.2: late capabilities
- With CFW 0.8.6 `init` arrives with `caps=0` and the capabilities come later; the worker is now created
  the first time they are present.

## 0.3.1: minimal menu
- The menu is a single "Open N57 Monitor" row plus a status line. Demo and test entries removed.

## 0.3.0: DDE over MOIP
- Car logs showed MOIP 06/F4 reaches JBE, CAS and KOMBI but not the DDE; tester F7 or FA reaches the DDE,
  which speaks KWP.
- New `src/moip.c` and `n57_session_open_moip`; profile v3 generated from `D73N57B0` with `tools/kwp_catalog.py`.

## 0.2.x: UDS over HSFZ and Tester Assistant (superseded)
- 0.2.0 to 0.2.1: UI on shared CFW LVGL, `n57-restore`, SDK pins.
- 0.2.3: Tester Assistant (`F0`) carrier over local HSFZ; no HSFZ route to CAN existed.
- 0.2.4 to 0.2.6: spawn wrapper keeps the supervisor PID, IPC directory moved from `/tmp` to `data_dir`,
  `present_rect` dirty-box rendering for speed.
- 0.2.8: logging through CFW (`host->log`, `spawn_logged`).
- 0.2.9 to 0.2.17: car diagnosis builds, passive MOST/TDA capture and local MOIP check (all removed in 0.3.x).
- 0.2.13: `menu=VehicleInformation` in `plugin.ini`.

## 0.1: first implementation
- Model, calculations, navigation, scheduler and wire protocol; six LVGL pages; CFW native module with four
  SH4 binaries; EdiabasLib as a host reference for 26 signals with 224 native comparisons; independent review
  fixes (PID inheritance, atomic RPM/torque pair, callback revocation before shutdown).
