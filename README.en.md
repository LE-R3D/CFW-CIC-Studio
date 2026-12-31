# CIC Studio

[Français](README.md) · **English**

Your own driving screens on the BMW CIC: gauges, bars, charts and lists, designed on a computer and shown in the car with live engine values.

![Three screens: Carbone, Horizon and Nuit](docs/images/ecrans.png)

*Pictures made on a computer, with simulated values.*

> **Experimental and unofficial project**, not affiliated with BMW. CIC Studio adapts
> [BMW CIC Live Monitor](https://github.com/josemalm32/cic-live-monitor) 0.9.1 by josemalm32 and is not an official version of that project.
> **Noncommercial use only** (see [Licence](#licence)).
>
> ⚠️ **You install and use it under your sole responsibility.** The authors are not liable for any damage, as far as the law allows. Read the
> [disclaimer](docs/en/disclaimer.md) before you start.

## Documentation

| Guide | What you will find |
|---|---|
| [Tested and compatible vehicles](docs/en/vehicles.md) | The test car, and how to check yours |
| [CFW-CIC-USB-CHECK, the check stick](docs/en/check-stick.md) | A USB stick that checks the CIC without installing anything |
| [Installation](docs/en/installation.md) | Every step, the settings and common problems |
| [HTML editor guide](docs/en/editor.md) | Every feature, with pictures and the French button names translated |
| [Russian, Arabic, Chinese, Japanese](docs/en/fonts.md) | How these scripts get onto the CIC, and their limits |
| [In the car](docs/en/in-the-car.md) | The controls, the lists, live timing and every setting |
| [How the project works](docs/en/how-it-works.md) | The building blocks, the path of the data, safety |
| [Load on the CIC and optimisations](docs/en/cic-load.md) | The study of version 0.9.14, and how to go easy on the CIC |
| [Disclaimer](docs/en/disclaimer.md) | Your responsibilities and the limits of the authors' |
| [Roadmap](docs/en/roadmap.md) | Navigation in the head-up display and CIC Studio on the screen |

## Vehicles

**Tested in one car only**: a 2012 BMW 535d xDrive Touring (F11), N57 engine, CIC HIGH. Other E and F series cars with a CIC HIGH and a
recognised engine **should** work, but have not been tested. [Check yours](docs/en/vehicles.md),
or let the [check stick](docs/en/check-stick.md) look at the CIC.

## What the editor can do

| | |
|---|---|
| ![Templates](docs/images/studio-modeles.png) | ![Design](docs/images/studio-design.png) |
| Ready-made **templates** suited to the engine | **Design**: shape, colours and sizes of each element |
| ![xDrive](docs/images/studio-xdrive.png) | ![Logo](docs/images/studio-logo.png) |
| **xDrive panel** for F series and some E series cars | **Logo**: import your own image |

The editor prepares **three complete screens**, which the car imports together: Default, Screen 1 and Screen 2. [The three screens](docs/en/editor.md#the-three-screens)

The emblems shown are original drawings made for this project.

## What you need

- A **CIC HIGH** with `REMOTE_HMI` enabled.
- The version of `HmiMain`, the display program of the CIC, **checked by yourself**: the stick does not read it. [Why](docs/en/check-stick.md#what-you-have-to-check-yourself)
- **[CFW](https://github.com/josemalm32/cic-plugin-framework) 0.12.5** by josemalm32, installed first. It is not supplied here: [`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip).
- To remove it some day: [`CFW-Uninstaller-0.12.5.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-Uninstaller-0.12.5.zip), by the same author.
- A check with the **[check stick](docs/en/check-stick.md)**, before installing anything.
- A FAT32 USB stick.

The app only **reads** the ECUs. It writes, codes and clears nothing in the car.

## In short

1. **Check your car first** with `CFW-CIC-USB-CHECK-<version>.zip`, on an empty USB stick. It installs nothing and writes a report: go on if it says
   "compatible". [Check stick](docs/en/check-stick.md)
2. Enable `REMOTE_HMI`, install [CFW](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip), then `CIC-Studio-<version>.zip` from a USB stick. [Detailed steps](docs/en/installation.md)
3. Design your pages in `CIC-Studio-<version>.html`, then **Exporter USB**. [Editor guide](docs/en/editor.md)
4. In the car: **Vehicle Information > CIC Studio > Settings > Import screens from USB**.

> ⚠️ **Updating:** uninstall CIC Studio **before every update**, and restart the CIC **after every uninstallation**.
> [How to do it](docs/en/installation.md#update-and-uninstall)

![The editor](docs/images/editeur.png)

## Contents of the repository

| Folder | Role |
|---|---|
| [`studio/`](studio) | The screen editor: a web page that opens in a browser, even offline |
| [`plugin/`](plugin) | The CIC app, which reads the values and draws the screens |
| [`outils/`](outils) | Checks, build and simulation on a computer |
| [`docs/`](docs) | Guides |

## Test status

Every version goes through automated tests and a simulation of the CIC's processor. A simulation is not a test in a car: smoothness and values
depend on the vehicle. Make your first test while parked, and do not change any settings while driving.

## Report a problem

For a problem with the installation or in the car, run the [check stick](docs/en/check-stick.md) first: its report often gives the answer, and the
form asks for it.

Open the **Issues** tab, then **New issue**, and fill in the form. English is welcome. **First remove the VIN from photos and the GPS position
from CSV logs.**

For a security problem, follow [SECURITY.md](SECURITY.md) instead.

## Build

```bash
sudo apt-get install -y gcc gcc-14-sh4-linux-gnu libc6-dev-sh4-cross mksh nodejs
bash outils/verifier.sh
```

## Thanks

Many thanks to **[josemalm32](https://github.com/josemalm32)**. CIC Studio would not exist without the work they share freely:

- **[CFW](https://github.com/josemalm32/cic-plugin-framework)**, which makes extra apps possible on the CIC;
- **[BMW CIC Live Monitor](https://github.com/josemalm32/cic-live-monitor)**, the project CIC Studio adapts: engine reading, 85 profiles, pages and the
  first editor;
- **[xDrive](https://github.com/josemalm32/cic-xdrive)** and **[BMW Diagnostics](https://github.com/josemalm32/cic-bmw-diagnostics)**, the source of the
  information behind the xDrive panel;
- **[Android Auto for the CIC](https://github.com/josemalm32/bmw-cic-androidauto)**, which works next to CIC Studio in the test car.

If you like CIC Studio, please star these projects too. josemalm32 did not take part in this adaptation and is not responsible for it: report CIC
Studio problems here, not there.

## Licence

[PolyForm Noncommercial 1.0.0](LICENSE.md), like Live Monitor and CFW, on which this project is based. You may use, change and share it free of
charge. Selling it, installing it for money or adding it to a paid product requires the agreement of
[josemalm32](https://github.com/josemalm32). Credits and third-party material: [NOTICE.md](NOTICE.md).

BMW, M and xDrive are trademarks of BMW AG, mentioned only to describe compatibility.
