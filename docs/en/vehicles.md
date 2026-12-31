# Tested and compatible vehicles

[Français](../fr/vehicules.md) · [Back to the start page](../../README.en.md)

## In short

- **Only one car has been used for testing**: a 2012 BMW 535d xDrive Touring (F11).
- **Other E and F series BMWs with a CIC HIGH should work**, but nobody has checked this with CIC Studio yet.
- The head unit matters more than the model: you need a **CIC HIGH**, not a CIC MID and not an NBT.

## The test car

| | |
|---|---|
| Model | BMW 5 Series Touring 535d xDrive, F11, 2012 |
| Engine | N57, 6-cylinder diesel, ECU identified as `D73N57E0` |
| Head unit | CIC HIGH "Navigation Professional" (option 609), Harman/Becker, BMW part number 65 12 9 289 247 |
| Software | CFW 0.12.5 by josemalm32, installed over 0.12.0 |

### What has been seen working in this car

| Feature | Result |
|---|---|
| Screens, gauges, menus and settings in French | Work |
| Engine speed, power, torque, boost, oil, coolant | Live values |
| Particulate filter: soot, ash, pressure, temperature, distance, regeneration in progress | Live values |
| Air and injection: intake pressure and target, air mass, rail pressure and target, injected quantity | Live values |
| Cylinder corrections 1 to 6 | Live values |
| Importing screens made in the editor | Works |
| Size of the curves, set in the editor (0.9.16) | Works |
| The three screens Default, Screen 1 and Screen 2 (0.9.20) | Are displayed correctly |
| [CFW-CIC-USB-CHECK](check-stick.md) 1.2 | Says "compatible", then restarts the CIC |

The car has been driven with several versions, up to 0.9.18, and 0.9.20 has been installed in it. On 31 December 2026 CFW 0.12.5 and the trial version 0.9.21 were installed without a problem, with the engine running. The rev bar that warns before the red zone, the DSC state and the quick return from the
multimedia and navigation screens are confirmed there, and so is the choice of the language (0.9.18).

**Return from another application, from the log of 0.9.17:** the first picture comes 4.4 to 5.2 s after the request. CFW takes 1.1 to 1.8 s of that to open the
screen. In 8 returns, cameras included, the values were in the first picture 5 times and came 0.4 s later the other 3 times. 0.9.17 saves half a second at most, and not at
every return.

### Not available in this car

- Actual front axle torque: the car does not answer this request.
- Oil level and tyre pressure: the app cannot read them on any model.
- Lambda, with 0.9.22. The read added afterwards has not been tried in a car yet.
- Ignition timing, throttle, wastegate and low fuel pressure: the profile of this diesel does not provide them.

## Other cars

> **Likely compatibility, not proven.** It is based on the 85 read profiles of BMW CIC Live Monitor 0.9.1, which recognise 182 ECU
> identifiers. CIC Studio has not been tested on any of these models.

> **Before installing anything**, run the [CFW-CIC-USB-CHECK stick](check-stick.md): it checks the CIC, the free space and the display and installs nothing. The
> points below complete it, or help before you buy a car or a CIC.

### 1. Check the head unit

You need all three:

1. a **CIC HIGH**. On an original car this is "Navigation Professional", option **609** in a VIN decoder. Option 609 also exists with the
   NBT, which is not compatible, so check the production date too;
2. **`REMOTE_HMI` enabled** (see [installation](installation.md));
3. **[CFW 0.12.5](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip)**. Also check the version of `HmiMain`, the display program of the CIC, yourself: from B0909 to B1008 (2009-2010), take CFW 0.12.3 or newer ([`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip)).

Periods in which BMW fitted the CIC, according to [BimmerTech](https://www.bimmer-tech.net/blog/item/54-bmw-cic-nbt-nbtevo). These dates are
approximate and vary by country:

| Series | Chassis | CIC fitted from about… to… |
|---|---|---|
| 1 | E81, E82, E87, E88 | 09/2008 to 03/2014 |
| 1 | F20, F21 | 09/2011 to 03/2013 |
| 3 | E90, E91, E92, E93 | 09/2008 to 10/2013 |
| 3 | F30, F31 | 02/2012 to 11/2012 |
| 5 | E60, E61 | 11/2008 to 05/2010 |
| 5 | F07 | 10/2009 to 07/2012 |
| 5 | F10, F11 | 2010 to 09/2012 |
| 6 | E63, E64 | 11/2008 to 07/2010 |
| 6 | F06, F12, F13 | 12/2010 to 03/2013 |
| 7 | F01, F02, F03, F04 | 11/2008 to 07/2013 (F04: 06/2015) |
| X1 | E84 | 10/2009 to 06/2015 |
| X3 | F25 | 10/2010 to 04/2013 |
| X5, X6 | E70, E71 | 10/2009 to 06/2013 (E71: 08/2014) |
| Z4 | E89 | from 04/2009 |

An older car can qualify if a CIC HIGH was retrofitted.

### 2. Check the engine

| Engine | Example models |
|---|---|
| **Diesel** N47 | 118d, 120d, 318d, 320d, 520d, X1, X3 |
| **Diesel** N57 | 325d, 330d, 530d, 535d, 730d, X5, X6 |
| **Diesel** M57 | 325d, 330d, 335d, 530d, 535d, X3, X5 |
| **Diesel** M47 | 118d, 120d, 318d, 320d, 520d, X3 |
| **Diesel** M67 | 740d, 745d |
| **Petrol** N45, N46 | 116i, 118i, 318i, 320i |
| **Petrol** N43 | 118i, 318i, 320i, 520i |
| **Petrol** N13, N20 | 116i, 320i, 328i, 528i, X1, X3 |
| **Petrol** N51, N52 | 325i, 330i, 525i, 530i, Z4 |
| **Petrol** N53, N54 | 135i, 325i, 330i, 335i, 535i |
| **Petrol** N55 | 135i, 335i, 535i, X3, X5 |
| **Petrol** M54 | 525i, 530i, 730i |
| **Petrol** N62, N63 | 540i, 545i, 550i, 650i, 750i, X5, X6 |
| **Petrol** N73, N74 | 760i |
| **Petrol** S54, S55, S63, S65, S85 | M3, M4, M5, M6, Z4 M |

These models are the examples shown in the editor; some never had a CIC HIGH from the factory. The car identifies its own ECU. If the ECU
is not recognised, the app does not invent any values.

### 3. What can differ between cars

- **The number of measures.** An N57 offers up to 28 with 0.9.22, and 30 with battery and lambda (experimental, not tried in a car yet). A missing value is shown as dashes.
- **The xDrive panel**: F series with a recognised ICM and transfer case, tried in the F11. Since 0.9.22 also the transfer cases of the E90, E91 and E92, the
  X5 and X6 E70 and E71, and the X1 E84: front torque, target and state of the clutch. These E series reads have not been tried in any car. The E60 and E61
  are not in the list.
- **The screen**: 1280 × 480 and 800 × 480 are both supported. The car drawing of the xDrive panel only appears at 1280 × 480.

## Tried it on another car?

Open an **Issue** with the model, year, engine, CFW version, the report of the [check stick](check-stick.md) and what does or does not work. That is how the list of tested cars will grow.
Remove the VIN from photos and the GPS position from logs.
