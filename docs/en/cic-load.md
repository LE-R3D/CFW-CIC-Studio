# Load on the CIC and optimisations

[Français](../fr/charge.md) · [Back to the start page](../../README.en.md)

A CIC is an old device cooled by a single fan. CIC Studio has therefore been studied, then made lighter, so that it asks for as little work as
possible. This study covers version **0.9.14**.

## In short

- **Sport page of the Carbone theme: 32 % less computing** than before the optimisations, just as smooth. **53 % less** with the limit of 30
  pictures per second.
- **Standard gauges without a theme: 83 % less computing**, and twice as smooth.
- **Nothing runs for no reason**: when the page is hidden there is no drawing and no request to the engine.
- **No writes** to the CIC while a page is shown, unless you switch on the CSV log.

> **What these numbers do not tell you.** They come from a **simulated** processor. No temperature has been measured in a car. Less computing is
> a step in the right direction for the hardware, but **nothing allows us to promise that wear is prevented**.

## Measurements of version 0.9.14

Unit: millions of instructions per second asked of the processor. Lower is better.

### Before and after the optimisations

| Page, needles moving | 0.9.10, before | 0.9.14 | 0.9.14, 30 pictures/s limit |
|---|---|---|---|
| Sport, Carbone theme | 88 | **60** (−32 %) | **41** (−53 %) |
| Standard gauges, no theme | 268 | **46** (−83 %) | **33** (−88 %) |
| "Style CIC" gauges, no theme | 67 | **110** (+64 %) | **79** (+18 %) |

The last row is an exception: these older gauges now show 48 pictures per second instead of 24. Each picture costs a little less, but there are
twice as many. **Prefer a theme**, or switch on the limit of 30 pictures per second.

Between 0.9.11 and 0.9.14 the Carbone Sport page went from 56 to 60: that is the price of steadier needles.

### Page by page, with the supplied screens (M Sport blue)

| Situation | Load | Pictures/s |
|---|---|---|
| Sport: two gauges and a rev bar | 66 | 50 |
| Sport, limited to 30 pictures/s | 52 | 30 |
| Turbo: one gauge and a chart | 29 | 49 |
| xDrive | 15 | 7 |
| Sport +: rev bar and two values | 9 | 17 |
| FAP, Injecteurs: charts and values | 6 | 1 |
| Sport, steady values | 3 | 0 |
| BMW list | 3 | not applicable |
| Page hidden for more than 20 s | almost 0 | 0 |

The cost comes from **large moving gauges**. When nothing changes, nothing is redrawn.

For reference, Renesas quotes up to [1,080 million instructions per second](https://design-reuse.com/news/12460/renesas-technology-600-mhz-superh-sh7785-performance-multimedia-systems.html)
for this type of processor. The real rate is lower and is not known here.

### Other components

| Component | What 0.9.14 does |
|---|---|
| Engine ECU, page with gauges | 8 read requests per second |
| Engine ECU, Sport page with rev bar | 18 requests per second, so that the bar reacts in time |
| Engine ECU, page hidden | No requests, unless a CSV log is running |
| ECU that does not answer | One attempt every 2 s for a minute, then every 5, 10 and finally 30 s |
| Storage, no log | No writes while a page is shown |
| Storage, with CSV log | One write every 5 s instead of every second |
| Memory for backgrounds | Preparation in advance limited to 16 MB |

## What was optimised

| Optimisation | How |
|---|---|
| **Built for speed** | The same drawing takes fewer instructions. The app grows by 35 KB |
| **Keep the gauge background** | The background is drawn once; only the needle is redrawn |
| **Redraw only what changes** | A steady value costs almost nothing |
| **Limit the pictures** | "Smoothness" setting: maximum, or about 30 pictures per second |
| **Slow down by itself** | If drawing gets slow, the app shows fewer pictures and simplifies the motion |
| **Read only what is visible** | Other measures are not requested |
| **Stop when the page is hidden** | Menu, camera or another BMW screen: no more drawing, and reading ends after 20 s |
| **Group the log writes** | Five times fewer writes |

The 0.9.11 optimisations were checked picture by picture: the display stayed identical, pixel by pixel.

## Reduce the load further

1. **CIC Studio > Settings > Smoothness: 30 pictures/s.**
2. Choose a theme, especially instead of the older "Style CIC" gauges.
3. For long drives, prefer a page without large gauges, such as **Sport +**.
4. In the editor, watch the load gauge in the **Thème** window.
5. Switch on the CSV log only for a measuring session.

## Heat and wear: what is known

- A [single fan](https://www.manualslib.com/manual/1764038/Bmw-F01.html?page=62) cools the whole device, including the hard disk.
- Heat and large temperature swings [age electronics](https://www.electronics-cooling.com/2026/01/rethinking-thermal-design-priorities-in-electronics-packaging/).
  Reducing the computing is therefore a sensible precaution.
- **No source we found links a CIC failure to the load of an app.** Age and the hard disk are also named as causes of failure, without data to
  support it.

### Still to be measured in a car

1. Switch on **Logging** in **Settings > CFW**, then leave the Sport page on for 10 minutes, parked outdoors. The `perf:` lines of the log give the
   real smoothness and drawing time.
2. Compare the temperature of the CIC after 20 minutes on a BMW screen and after 20 minutes on the Sport page, if the diagnostic tool provides it.

## Method

The real app file runs in a simulated SH4 processor (QEMU 8.2) at 1280 × 480, with a simulated engine that answers in 40 ms. Engine speed, torque
and pressure rise and fall all the time, which is an unfavourable case. Instructions are counted for 8 seconds. Two sets of measurements of the
Sport page agree to within 3 %.

The copy of the picture to the screen, made by CFW, is not counted. Nor is anything else the CIC does.

To repeat the measurements: [`outils/banc/charge/`](../../outils/banc/charge).

---

You install and use this at your own risk: read the [disclaimer](disclaimer.md).
