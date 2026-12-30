# Roadmap

[Français](../fr/objectifs.md) · [Back to the start page](../../README.en.md)

> This page describes a **direction**, not available features. Nothing about the head-up display is part of CIC Studio or installed in the
> test car today.

## The vision

Give each part of the car one job:

| Place | Intended role |
|---|---|
| **Head-up display (HUD)** | Waze guidance: next manoeuvre, street name, distance |
| **Speakers** | Music, voice guidance and Waze speed camera alerts |
| **Centre screen** | CIC Studio, with the engine values |
| **In the background** | Android Auto, running Waze and the music |

Today you have to choose between seeing the navigation and seeing the engine. The goal is to have both without taking your eyes off the road.

## Where we are

| Step | Status |
|---|---|
| CIC Studio in the test car | ✅ Works |
| Android Auto in the same car ([AAPlugin 1.1.3](https://github.com/josemalm32/bmw-cic-androidauto) by josemalm32) | ✅ Works |
| Android Auto guidance in the factory HUD | 🔎 Studied, not installed |
| Both together on a drive | ⏳ To be tried |

### The chosen route for the HUD

The independent project [bmw-cic-hud-carplay](https://github.com/Pedro98XX/bmw-cic-hud-carplay) by Pedro98XX (GPL-3.0) sends Android Auto
guidance to the factory HUD: arrow, street and distance.

- Its version **1.4**, for Android Auto without CarPlay, is the one to try first. Its author reports successful tests in a 2008 E61 and a 2012 F13.
- It needs a factory HUD and a specific CIC software version. The version in the test car still has to be read.
- **Speed camera alerts do not go to the HUD**: they would stay spoken.
- From reading the code, both modules should be able to run side by side. No in-car test has confirmed this yet.

That project stays separate: its code is not copied here, and its licence is different.

## Next steps

**1. Consolidate CIC Studio**
- Confirm the return from Android Auto (0.9.15) and the size of the curves (0.9.16) in the car.
- Confirm cylinder corrections 5 and 6.
- Collect test reports from other cars and engines.

**2. Try the HUD**
- Read the CIC software version.
- Make sure there is a way back before installing anything.
- Install version 1.4 and test it on its own, parked and then on the road.

**3. Make everything work together**
- Android Auto in the background, CIC Studio on the screen, guidance in the HUD.
- Measure how smooth it is. Android Auto is demanding for the CIC; limiting its frame rate is one option.

**4. Make the project easier to use**
- An English version of the editor.
- Configurations shared by users.

The order may change and no dates are promised. Have an idea? Open an **Issue** with the "Idée" (idea) form.
