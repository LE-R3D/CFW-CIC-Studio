# Installation

[Français](../fr/installation.md) · [Back to the start page](../../README.en.md)

There are three stages: prepare the car, install **CFW** (the base that makes extra apps possible), then install **CIC Studio**. The editor
needs no installation: it is a web page.

> **Before you start.** You are changing the software of a head unit, under your sole responsibility: read the [disclaimer](disclaimer.md). Stay parked, connect a stable power supply to the
> battery, and do not switch off the ignition or remove the stick during the process.

## 1. What you need

| Item | Where to get it |
|---|---|
| A compatible CIC HIGH | [Check your car](vehicles.md) |
| `REMOTE_HMI` enabled | Coded once, see step 2 |
| A **FAT32** USB stick | |
| `CFW-0.12.0-usb.zip` | [CFW by josemalm32](https://github.com/josemalm32/cic-plugin-framework) |
| `CIC-Studio-<version>.zip` | **Releases** page of this repository, or the author while that page is empty |
| `CIC-Studio-<version>.html` | Same place. This is the editor, for your computer |

## 2. Enable `REMOTE_HMI`

With your usual BMW coding software, set `REMOTE_HMI` to `aktiv` in the CIC. This is the most technical step: if you have never coded a
car, get help. CIC Studio does not do this coding itself.

## 3. Install CFW

Skip to step 4 if the car already has **Settings > CFW**.

1. Extract the **whole** content of `CFW-0.12.0-usb.zip` to the root of the stick. You should see `copie_scr.sh`, `CFW/` and `plugins/`.
2. With the ignition on, wait until the CIC has fully started, then insert the stick.
3. A progress screen appears. Let it finish: the CIC restarts by itself if something changed.
4. After the restart, check that **Settings > CFW** is there.

The result is written to `CFWINSTALL.TXT` on the stick:

| Line | Meaning |
|---|---|
| `APP_INSTALLED` | App added |
| `APP_UPDATED` | App updated |
| `APP_SAME` | Already up to date |
| `APP_KEPT` | The version on the CIC was kept |
| `APP_REMOVED_BY_USER` | You had removed it, so it is not put back |
| `APP_NEEDS_CFW` | A newer CFW is required |

## 4. Install CIC Studio

1. Extract `CIC-Studio-<version>.zip` to the root of the stick. You should see **`plugins/cic-studio-s2/`**, not a folder inside another one.
   If Windows refuses to extract it: right-click the ZIP, **Properties**, tick **Unblock**, then **OK**.
2. Insert the stick, car parked and CIC started.
3. Open **Settings > CFW**, then the page that installs and manages apps, and choose **CIC Studio**.
4. Open **Vehicle Information > CIC Studio**. The first row of the menu shows the version and the code of the screens in use.

On first start the supplied screens are shown. You can switch configuration in **Settings**, or import your own.

## 5. Import your screens

1. In the editor, use **Exporter USB** ([full guide](editor.md#export-to-the-car)). Choose **CIC Studio**. The file must be here:
   `CFW_DATA/cic-studio-s2/screens.txt`.
2. In the car: **CIC Studio > Settings > Import screens from USB**.
3. Compare the eight-character code shown in the car with the one in the editor. If they match, it is the right file.

A file with an error changes nothing: the car shows the line and the reason.

## 6. Settings in the car

In **CIC Studio > Settings**:

| Setting | Effect |
|---|---|
| Screens | Switch between the supplied configurations and yours; nothing is deleted |
| Power | PS or kW |
| Layout | Built-in pages as gauges, digital, bars or minimal |
| Night mode | Darkens the screens |
| Smoothness | Maximum, or 30 pictures per second to go easy on the CIC |
| Rev warning | How early the bar starts flashing, 0 to 0.8 s |
| Coolant, oil, boost warning | Your own thresholds |
| CSV log | Record a session, then export it to the stick for the Chronos page |
| Reset session peaks | Clears the maximum values stored by the app |
| Standard screens | Removes your imported file |

The app is in French, in Spanish, or in English for every other CIC language.

## Update and uninstall

- **Update**: repeat step 4 with the new ZIP. Your imported screens are kept.
- **Remove CIC Studio**: in the CFW app manager, **Options > Remove**.
- **Remove CFW**: use `CFW-Uninstaller-<version>.zip`, supplied by josemalm32.

CIC Studio is installed next to BMW CIC Live Monitor and Android Auto (AAPlugin), and does not replace them. Prepare Android Auto and CFW on
**two separate sticks**: both installers use the same file name, `copie_scr.sh`.

## Troubleshooting

| Problem | What to check |
|---|---|
| The app is not offered | The path `plugins/cic-studio-s2/` at the root, a FAT32 stick, CFW 0.12.0 |
| The import does not find the file | The exact path `CFW_DATA/cic-studio-s2/screens.txt` |
| Dashes instead of values | The engine must be running; the measure may not exist on this ECU |
| The needle is not smooth | Settings > Smoothness, or a lighter theme (see the load gauge in the theme window) |
| Something else | Open an **Issue**, without VIN or GPS position |
