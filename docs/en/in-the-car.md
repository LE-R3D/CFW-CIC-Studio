# In the car

[Français](../fr/dans-la-voiture.md) · [Back to the start page](../../README.en.md)

Open **Vehicle Information > CIC Studio**. The app follows the language of the CIC, or the one you choose in [Settings](#the-settings). Do not change any settings
while driving.

> **Before an update**, uninstall CIC Studio, then restart the CIC: [how to do it](installation.md#update-and-uninstall).

## The menu

| Row | What it opens |
|---|---|
| **Graphic view**, followed by a name and a code | Your pages in full screen. The code is the one from the editor: it tells you which file is in use |
| Your **lists** | The values in BMW's own layout. Without lists of your own: Driving, Engine, DPF or Petrol |
| **Settings** | All the settings below |
| **Performance** | Live timing |

## The graphic view

| Action | iDrive controller |
|---|---|
| Change page | Turn, or push left or right |
| Leave | Back |

The tabs at the bottom show your pages, then **Settings**. Dashes `--` replace a value that is missing or too old.

If Android Auto, the map or a BMW menu covered this view, it **opens again by itself** on the same page when you come back to CIC Studio. After
**Back** you stay in the menu. For ten minutes, coming back does not wait for the engine to be identified again; nothing is asked of the car
meanwhile, unless the CSV log is on.

The **built-in pages** of Live Monitor (Driving, Engine, DPF or Petrol, Charts) have extra controls. They only appear if your project contains them
([Modèles > Pages standard](editor.md#pages-and-templates)):

| Action | iDrive controller |
|---|---|
| Change the Driving layout: gauges, digital, bars, minimal | Push up or down |
| Choose a value on the other pages | Push up or down |
| See the detail of a value, with its peak | Press |
| Put this value in a chart | In the detail: left chooses the slot, right puts it there |

## The BMW lists

- **Press** a value to show the **session peaks**, and again to hide them.
- The **OPTION** key opens a menu: reset the peaks, export the logs, switch on the CSV log.
- A value beyond your threshold is followed by the word **WARNING**.

## Performance: live timing

This page uses the speed given by the CIC. It does not query the engine and needs neither a log nor a computer.

- speed, and current acceleration in g and m/s²;
- peak acceleration and peak braking;
- acceleration: 0-100, 100-200, 80-120 and 0-200 km/h;
- braking: 100-0, 200-100, 80-0 and 130-0 km/h;
- for each range: time, distance and average g.

It measures while this page or the graphic view is shown, not in the BMW lists or menus. Its accuracy has not been checked in a car yet.

Press the **Last times** or **Best times** row to switch between them. A star `*` marks a less precise measurement. **Clear this session** asks for
confirmation and only works when stopped. If the car does not give its speed to the CIC, the page says so.

Keep these measurements to a closed circuit. For a fuller analysis with curves, use [Chronos in the editor](editor.md#chronos-time-your-runs).

## The settings

| Setting | Effect |
|---|---|
| **Language** | Automatic (the one of the CIC), or English, Español, Français, Deutsch, Italiano, Nederlands, Português, Polski. Your own names and titles are not translated |
| **Power** | PS or kW |
| **Coolant, oil, boost warning** | Switches your threshold on; the row below changes it |
| **Night mode** | Darkens the pages. Only visible if your screens have a theme |
| **Screens** | The screen in use: Default, Screen 1 or Screen 2. At first, M Sport blue for the first two and M Sport amber for screen 2. Nothing is deleted |
| **Limit to 30 pictures/s** (Smoothness) | [Goes easy on the CIC](cic-load.md); needles are slightly less smooth |
| **Rev warning** | How early the bar starts flashing: no lead, 0.2, 0.4 (usual), 0.6 or 0.8 s |
| **Layout** | For the built-in Driving page: gauges, digital, bars or minimal |
| **Second engine ECU** | For engines that have two |
| **CSV logging** | Records every engine measure, the speed and the **position** |
| **Export logs to USB** | Copies the logs to `CFW_DATA/cic-studio-s2/` on the stick |
| **Reset session peaks** | Clears the peaks |
| **Import screens from USB** | Reads `screens-default.txt`, `screens.txt` and `screens-2.txt` in `CFW_DATA/cic-studio-s2/`, in one go. If one is missing, the car keeps its own. With an error in any of them, nothing changes |
| **Back to the standard screens** | Deletes your imported screens: the three choices show the ones supplied with the app again |

At the bottom the app shows the ECU it recognised and the state of the connection.

## The CSV log

The app keeps at most 100 MB of logs. Recording continues even when you leave the page. Remember to switch it off: it writes to the CIC's storage every
5 seconds.

**It contains your position.** Before sharing it, make a copy with the **CSV sans position** button (CSV without position) in the editor.
