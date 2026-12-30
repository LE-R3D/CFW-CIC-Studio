# CFW-CIC-USB-CHECK, the check stick

[Français](../fr/cle-verification.md) · [Back to the start page](../../README.en.md)

**CFW-CIC-USB-CHECK** is a USB stick that tells whether **CFW** and **CIC Studio** can be installed in your car, **without installing anything**.

> **Tried in one car only**, a 535d F11 where CFW already worked. Version **1.2** ran every check there, said "compatible" and restarted the CIC.
> Take it or a newer one: 1.0 did not start, and 1.1 wrongly said "not compatible". You use the stick at your own risk: read the
> [disclaimer](disclaimer.md).

## Using it

1. Take an **empty** stick, **FAT32**. Do not mix it with the installation stick of CFW or Android Auto: they use the same file name,
   `copie_scr.sh`.
2. Extract **all** of `CFW-CIC-USB-CHECK-<version>.zip` to the root: `copie_scr.sh`, `LISEZMOI.txt` and the `VERIFICATION/` folder. The ZIP
   is on the [Releases](https://github.com/LE-R3D/CFW-CIC-Studio/releases) page.
3. Car standing still, ignition on, CIC fully started and showing a BMW menu: insert the stick.
4. A "CIC PLUGIN FRAMEWORK" screen appears. It is the display test: CFW is not being installed.
5. **The CIC restarts by itself.** That restart means that the report was written to the stick and read back without an error. Wait until the
   CIC is back, then take the stick out.
6. Open `RAPPORT-001.TXT` on a computer. It is in French, then in English, and its last line is `END OF REPORT`.

### If the CIC does not restart

| On the screen | Meaning |
|---|---|
| `ALREADY DONE` | This result is already on the stick. To do it again, delete the file `RAPPORT-001.TXT` |
| `REPORT NOT WRITTEN` | The stick is full, protected or damaged: take another one |
| `20 REPORTS, EMPTY THE STICK` | Delete the old reports |
| Nothing, but `VERIFICATION/JOURNAL.TXT` is on the stick | The CIC read the stick, then stopped. Add `JOURNAL.TXT` and `EN-COURS.TXT` to your message |
| Nothing, and no `JOURNAL.TXT` | The CIC did not start the stick: `copie_scr.sh` must be at the root and not in a folder, the stick FAT32, and inserted once the CIC has started |

Without a report there is **no conclusion**, good or bad.

## Reading the result

| Result | Meaning |
|---|---|
| **COMPATIBLE** | All the conditions that were checked are met. This is not a guarantee |
| **TO CONFIRM** | Nothing speaks against it, but one point could not be checked. The report says which |
| **NOT COMPATIBLE AS IT IS** | A condition is missing. The report says which, and what to do when there is a way |

## What it checks

| Point | Condition |
|---|---|
| BMW menus and flash | The BMW plugin folder exists, with 64 KiB free. CFW refuses to install below that |
| Hard disk | 4 MiB free for CFW, CIC Studio and their temporary copy |
| Other plugins | Enough free numbers are left for CFW |
| Display | A real test of drawing over the BMW screen, at 1280 × 480 or 800 × 480 |
| Already installed | The versions of CFW and CIC Studio, if they are there |

## What you have to check yourself

The stick does **not** check these three points, and the report says so:

- **`REMOTE_HMI`**: check it with coding software ([installation](installation.md));
- **`HmiMain`**, the display program of the CIC: checking its version is up to you. On a CIC of 2009-2010 (versions B0909 to B1008), take
  CFW 0.12.3 or newer ([`CFW-0.12.4-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.4/CFW-0.12.4-usb.zip)), otherwise the apps can be missing in the menus;
- **the engine**, and so the list of the measures you will get. See the [vehicles](vehicles.md).

## Why your settings are safe

- It reads the CIC and only writes to **the stick** and to **RAM**, which a restart clears. It does not touch the flash, the hard disk or the
  coding, and talks to no ECU.
- The CIC restarts only after the report was read back, and **only once per result**: a stick left in place does not restart it in a loop.
- If the display test has blocked the CIC, the next check leaves it out.
- The report has no VIN and no GPS position. It gives the names of the installed plugins and the date of the CIC.
