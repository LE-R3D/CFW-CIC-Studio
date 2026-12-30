# How the project works

[Français](../fr/fonctionnement.md) · [Back to the start page](../../README.en.md)

## The idea in one minute

The engine ECU knows dozens of values that BMW does not display. CIC Studio reads them and shows them on the original screen, in a layout you
design yourself.

```mermaid
flowchart LR
  A["HTML editor<br/>on the computer"] -->|"screens.txt on a USB stick"| B["CIC Studio app<br/>in the CIC"]
  B -->|"read request"| C["CFW<br/>diagnostic service"]
  C --> D["ECUs<br/>engine, ICM, VTG"]
  D -->|"values"| C
  C --> B
  B --> E["BMW screen"]
  B -->|"CSV log"| A
```

## The three building blocks

| Block | Role | Author |
|---|---|---|
| **CFW** | Makes extra apps possible on the CIC and gives them the screen, the knob and access to diagnostics | josemalm32 |
| **CIC Studio app** (`plugin/`) | Reads the values and draws the pages | This project, based on Live Monitor by josemalm32 |
| **CIC Studio HTML editor** (`studio/`) | Creates the pages on the computer | This project, based on Live Monitor by josemalm32 |

## The path of a screen

1. The editor writes each screen to a small text file: `screens-default.txt`, `screens.txt` and `screens-2.txt`.
2. The car checks every file completely before accepting any. With any error, nothing changes.
3. A copy is kept in the CIC. You can remove the stick.

The editor contains the app's own drawing code, translated for the browser. That is why the preview looks like the car.

## The path of a value

1. When a view opens, the app asks the engine ECU to identify itself and picks the matching profile out of 85.
2. It only requests the measures **visible on the screen**, so they arrive faster.
3. Needles move at an even speed from one value to the next.
4. When you leave the view it stops reading, unless a CSV log is running.

## Safety

- **Read-only.** The profiles only contain read requests. Nothing is coded, cleared or controlled in the ECUs.
- **Isolated app.** It runs on its own. If it stops, the BMW interface carries on.
- **Reversing camera and parking sensors come first.** The CIC takes the screen back when it needs it.
- **Private data.** The editor keeps everything in the browser. A CSV log can contain your position, so do not publish it as it is.
- **While driving.** Do not change any settings while driving.
- **Light load.** The app was optimised to go easy on the CIC: see the [study](cic-load.md).

## What CIC Studio does not do

- Show the map, Android Auto or music inside one of its pages, or open them with a button: CFW gives no access to them.
- Read the oil level or tyre pressure.
- Clear fault codes or start a regeneration.

## For developers

- [`plugin/docs/architecture.md`](../../plugin/docs/architecture.md): how the code is organised.
- [`plugin/docs/screens.md`](../../plugin/docs/screens.md): the `screens.txt` format.
- [`plugin/docs/validation.md`](../../plugin/docs/validation.md): what has been checked, version by version.
- [`CONTRIBUTING.md`](../../CONTRIBUTING.md): how to propose a change.
