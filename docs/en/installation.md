# Installation

[Français](../fr/installation.md) · [Back to the start page](../../README.en.md)

There are four stages: **check the car with the [CFW-CIC-USB-CHECK stick](check-stick.md)**, prepare it, install **CFW** (the base that makes extra apps possible), then install **CIC Studio**. The editor
needs no installation: it is a web page.

> **Before you start.** You are changing the software of a head unit, under your sole responsibility: read the [disclaimer](disclaimer.md). Stay parked and avoid any loss of power: connect a stable
> power supply to the battery or, outdoors only, keep the engine running. Do not switch off the ignition or remove the stick during the process.

## 1. What you need

| Item | Where to get it |
|---|---|
| A compatible CIC HIGH | Check it first with the check stick, step 2 |
| `CFW-CIC-USB-CHECK-<version>.zip` | [Releases](https://github.com/LE-R3D/CFW-CIC-Studio/releases) page of this repository |
| `REMOTE_HMI` enabled | Coded once, see step 3 |
| Two **FAT32** USB sticks | One for the check, one for the installation. Or a single one, emptied in between |
| [`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip) | [CFW by josemalm32](https://github.com/josemalm32/cic-plugin-framework) |
| `CIC-Studio-<version>.zip` | [Releases](https://github.com/LE-R3D/CFW-CIC-Studio/releases) page of this repository |
| `CIC-Studio-<version>.html` | Same place. This is the editor, for your computer |

## 2. Check the car before installing

**Do not skip this step.** The [check stick](check-stick.md) checks the CIC, the free space, the other plugins and the display. It installs
nothing.

1. Extract `CFW-CIC-USB-CHECK-<version>.zip` to the root of an **empty** stick.
2. Parked, with the CIC fully started, insert the stick and wait for the CIC to restart.
3. Open `RAPPORT-001.TXT` on a computer:

| Result | What to do |
|---|---|
| **COMPATIBLE** | Go to step 3 |
| **TO CONFIRM** | Follow what the report says. If in doubt, ask before installing |
| **NOT COMPATIBLE AS IT IS** | Do not install. Fix what the report names, then check again |
| No restart or no report | [No conclusion](check-stick.md#if-the-cic-does-not-restart): do not install yet |

The stick checks neither `REMOTE_HMI`, nor the version of `HmiMain`, nor the engine: [that is up to you](check-stick.md#what-you-have-to-check-yourself).

Keep this report: you are asked for it if you open an **Issue** about the car or the installation.

## 3. Enable `REMOTE_HMI`

With your usual BMW coding software, set `REMOTE_HMI` to `aktiv` in the CIC. This is the most technical step: if you have never coded a
car, get help. CIC Studio does not do this coding itself.

## 4. Install CFW

Skip to step 5 if the car already has **Settings > CFW**.

**Is an older CFW already there?** These same steps update it. Do not uninstall it first: the uninstaller, as supplied, also deletes the apps with their screens
and settings. CIC Studio needs CFW 0.12.0 or later.

1. Extract the **whole** content of [`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip) to the root of the stick. You should see `copie_scr.sh` and the folder `CFW/`.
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

## 5. Install CIC Studio

> **Is a version already installed?** Uninstall it and restart the CIC before you go on: [updating](#update-and-uninstall).

1. Extract `CIC-Studio-<version>.zip` to the root of the stick. You should see **`plugins/cic-studio-s2/`**, not a folder inside another one.
   If Windows refuses to extract it: right-click the ZIP, **Properties**, tick **Unblock**, then **OK**.
2. Insert the stick, car parked and CIC started.
3. Open **Settings > CFW > Install and manage apps** and choose **+ CIC Studio**. Wait until **Working...** is gone.
4. Open **Vehicle Information > CIC Studio**, then **Start CIC Studio**. The version is at the very bottom of **Settings**, opened from this menu.

> **No "+ CIC Studio"?** After CFW has been installed or updated, the CIC can take a while to see the stick. Leave it in, go back with **Back** and open
> **Install and manage apps** again, several times if needed.

On first start the supplied screens are shown. You can switch configuration in **Settings**, or import your own.

## 6. Import your screens

1. In the editor, use **Exporter USB** ([full guide](editor.md#export-to-the-car)). Choose **CIC Studio**. [The three screens](editor.md#the-three-screens) must be in
   `CFW_DATA/cic-studio-s2/`: `screens-default.txt`, `screens.txt` and `screens-2.txt`.
2. In the car: **CIC Studio > Settings > Import screens from USB**.
3. Compare the eight-character code shown in **Settings**, next to the configuration in use, with the one in the editor. If they match, it is the right file.
4. Switch between the screens in **Settings > Screens**: Default, Screen 1 or Screen 2.

A file with an error changes nothing: the car shows the line and the reason.

## 7. Use and set up the app

The controls, lists, live timing and every setting are explained in [In the car](in-the-car.md).

## Update and uninstall

> ⚠️ **Two important rules**
>
> 1. **Uninstall CIC Studio before every update.** Do not install one version over another.
> 2. **Restart the CIC after every uninstallation**, before you install anything.

**Updating CIC Studio**

1. In the car: **Settings > CFW > Install and manage apps**, **CIC Studio**, then **Options > Remove**.
2. **Restart the CIC.** If CFW does not offer to do it, switch off the ignition, lock the car and wait until the CIC is completely off, then switch the
   ignition on again.
3. Once the CIC has started, repeat [step 5](#5-install-cic-studio) with the new ZIP.

Your imported screens and your settings are in a folder of their own, which **Remove** keeps: you find them again after the update. To be safe, also keep
your project on the computer.

**Uninstalling**

- **CIC Studio**: steps 1 and 2 above.
- **CFW**: use [`CFW-Uninstaller-0.12.5.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-Uninstaller-0.12.5.zip), supplied by josemalm32. It restarts the CIC. As supplied, it also deletes the apps with their screens and
  settings; its documentation tells how to keep them.

CIC Studio is installed next to BMW CIC Live Monitor and Android Auto (AAPlugin), and does not replace them. Prepare Android Auto and CFW on
**two separate sticks**: both installers use the same file name, `copie_scr.sh`.

## Troubleshooting

| Problem | What to check |
|---|---|
| The installation fails or nothing appears in the menus | The report of the [check stick](check-stick.md), then `REMOTE_HMI` |
| The app misbehaves after an update | Uninstall it, restart the CIC, then install it again ([the two rules](#update-and-uninstall)) |
| The app is not offered | The path `plugins/cic-studio-s2/` at the root, a FAT32 stick, CFW 0.12.0 or later. The CIC can also [take a while to see the stick](#5-install-cic-studio) |
| The import does not find the file | The exact path `CFW_DATA/cic-studio-s2/screens.txt` |
| One of the three screens is not imported | CIC Studio 0.9.20 or later, and the exact names `screens-default.txt`, `screens.txt` and `screens-2.txt` |
| Dashes instead of values | The engine must be running; the measure may not exist on this ECU |
| The needle is not smooth | Settings > Smoothness, or a lighter theme (see the load gauge in the theme window) |
| Something else | Open an **Issue** with the report of the [check stick](check-stick.md), without VIN or GPS position |
