# CIC Studio HTML editor guide

[Français](../fr/editeur.md) · [Back to the start page](../../README.en.md)

CIC Studio HTML is where you design your screens. It is **a single file** that you open in a recent browser, preferably on a computer.
Nothing to install, nothing is sent over the Internet, and it works offline.

The preview is drawn by **the same code as in the car**. The values are simulated.

> **The editor interface is in French only.** This guide gives each French button name in bold, with its meaning.

![The editor](../images/editeur.png)

**Contents**: [First screen](#your-first-screen-in-five-minutes) · [The window](#the-window) · [Engine](#choose-your-engine) ·
[Pages](#pages-and-templates) · [Elements](#elements-and-measures) · [Design](#design-style-one-element) ·
[Theme](#thème-style-every-page) · [Drivetrain](#motricité-the-xdrive-panel) · [Logo](#logo) · [Cockpit](#cockpit-and-duo-sport) ·
[Lists](#listes-bmw-bmw-lists) · [Warnings](#alertes-warnings) · [Export](#export-to-the-car) · [Chronos](#chronos-time-your-runs) ·
[Limits](#limits)

## Your first screen in five minutes

1. Open `CIC-Studio-<version>.html`.
2. Click the engine at the top left and choose yours, then **Nouveau projet** (new project).
3. Click **Modèles** (templates) and pick a complete project, for example **Horizon**.
4. Click an element in the preview: move it, resize it, or double-click it to change its colours.
5. Click **Exporter USB** (export to USB), choose **CIC Studio**, then **Écrire sur la clé** (write to the stick).
6. In the car, parked: **CIC Studio > Settings > Import screens from USB**.

## The window

| Area | Content |
|---|---|
| Top | **Éditeur** (editor) or **Chronos** (timing), **Aide** (help), **Importer** (open a project), **Exporter USB** |
| Second row | Engine, then **Écrans** (screens), **Listes BMW** (BMW lists), **Alertes** (warnings), undo, redo, **Code** |
| Left | The measures you can add, and the elements **Courbe** (chart), **Régime** (rev bar) and **Texte** (text) |
| Centre | The preview, the choice of rendering, the style buttons and the strip of pages |
| Right | **Propriétés**: properties of the selected page or element |

Above the preview you choose the screen size (**1280 × 480** or **800 × 480**), the grid, animated values and full screen.

Below the preview there are three renderings:

- **0.9.1**: what BMW CIC Live Monitor would show, without styles;
- **Sans thème** (no theme): CIC Studio with a style per element;
- **Avec thème** (with theme): the full rendering, the one you normally use.

The project is saved automatically in the browser. Clearing the browser data deletes it, so keep a copy with **Exporter USB**.

## Choose your engine

Click the engine at the top left, then choose the fuel (**Diesel**, **Essence** = petrol, **Électrique** = electric), the family (N47, N57,
N55…) and, if you know it, the ECU (**Calculateur moteur**).

- **Nouveau projet** (new project) creates pages suited to that engine.
- **Appliquer le profil** (apply profile) keeps your pages and only changes the list of measures.

This choice is for the editor only. In the car the app identifies the ECU by itself.

## Pages and templates

A project has **1 to 8 pages**. In the car you move between them with the iDrive knob. Use the strip at the bottom to add and select pages. On
the right, **Avant** (before) and **Après** (after) change their order, **Dupliquer** makes a copy, **Supprimer** deletes, and you can rename them.

![Page templates](../images/studio-modeles.png)

| Templates | Content |
|---|---|
| Complete projects | M Sport bleu (blue), M Sport ambre (amber), Carbone, Horizon, Nuit: six ready-made pages |
| Duo Sport | One page with two large gauges, power and torque |
| BMW 535d xDrive | Sport, FAP (particulate filter), Turbo, Injecteurs (injectors) |
| Adaptés au profil | Pages made for the engine you chose |
| Live Monitor | The standard pages of the original project |

A complete project replaces yours; the other templates are added after the current page. Undo takes you back.

## Elements and measures

Click a measure, or drag it onto the preview. An N57 offers 28:

- **Principales** (main): engine speed, boost, power, torque, accelerator;
- **Températures**: coolant, oil, intake air, exhaust gas;
- **Air et turbo**: intake pressure, target, atmospheric pressure, air mass;
- **Injection**: rail pressure, target, injected quantity;
- **Filtre à particules** (particulate filter): soot, ash, regeneration, distance, temperature, differential pressure;
- **Cylindres**: corrections 1 to 6.

Petrol engines have their own measures, such as ignition timing or lambda, when their ECU provides them.

Each measure can be shown in several ways:

| Display | Use |
|---|---|
| **Cadran** (gauge) | Needle and scale |
| **Valeur** (value) | The number alone |
| **Barre** (bar) | Horizontal fill |
| **Courbe** (chart) | Change over time, up to 3 measures together |
| **Régime** (rev bar) | Engine speed bar that flashes near the red zone |
| **Texte** (text) | A free title |

Drag an element to place it, and pull its corners to resize it. **Position et dimensions** gives exact numbers.

In **Propriétés** (properties):

- **Nom affiché** (displayed name): your own name in English, French, German, Russian, Arabic, Chinese, Japanese… Leave it empty for the usual
  name, which the car translates. **Utiliser ce nom partout** applies it to every page.
- **Échelle personnalisée** (custom scale): minimum and maximum.
- **Zones de couleur** (colour zones): start of the high zone and of the red zone. For engine speed this is where the bar flashes.
- **Courbe** (chart): 30 seconds to 5 minutes, size of the numbers, and a scale for each measure (automatic, full or your own).

## Design: style one element

**Double-click** an element, or use the **Design** button.

![The Design window](../images/studio-design.png)

| Tab | Settings |
|---|---|
| **Couleurs** (colours) | Start, middle and end of the scale, marks, value, name |
| **Cadran** (gauge) or **Barre** (bar) | Eight shapes: Style habituel (usual), Blocs (blocks), Ruban (ribbon), Double filet (twin lines), Traits fins (thin lines), Perles (beads), Croissant (crescent), Inclinés (slanted); width, bezel, glow, numbers |
| **Aiguille** (needle) | Wide point with shadow, or thin line |
| **Texte** (text) | Name, and the size of the value, name and unit, each from 40 to 250 % |
| **Cadre** (frame) | No frame, thin outline or tinted background |

The **Niveau simulé** slider (simulated level) moves the value up and down so you can judge the result.

**Appliquer à** (apply to) sets the scope: this element, the same type on the page, or the same type in the whole project.

Ready-made palettes: Braise (ember), Glacier, Rubis (ruby), Émeraude (emerald), Violet, Platine (platinum), Motorsport.

## Thème: style every page

A theme changes the whole project at once. There are three bases: **Carbone** (orange), **Horizon** (blue) and **Nuit** (night, dark).

![The Theme window](../images/studio-theme.png)

| Tab | Settings |
|---|---|
| **Couleurs** (colours) | Shared palette and colours |
| **Fond** (background) | Smooth gradient or woven carbon, in your colours |
| **Cadrans** (gauges) | Bezel, ring width, glow, needle |
| **Nuit** (night) | Night mode, which you then switch on in the car |
| **Motricité** (drivetrain) | The drawing of the xDrive panel |
| **Récupération** (recovery) | When slowing down, show "Frein moteur" (engine braking) or "Récupération" in another colour instead of a negative number |
| **Partage** (sharing) | Send the theme alone, as a file or a code to paste |

An element styled in **Design** keeps its own colours when the theme changes. **Tout remettre comme le thème** (reset all to the theme) clears
them.

The gauge at the bottom estimates how much work the CIC has to do. If it is high the page may be less smooth: use fewer large gauges.

## Motricité: the xDrive panel

![Settings of the xDrive drawing](../images/studio-motricite.png)

Choose the drivetrain (**xDrive**, **sDrive** or **Sans dessin**, no drawing), the engine shown (**L4**, **L6** or **V8**), the tint of the metal,
and whether **Consigne AV** is shown. That value is the torque requested for the front axle, not a measured torque.

![An xDrive panel in the editor](../images/studio-xdrive.png)

This panel also shows the DSC state and the transfer case protection, on recognised F series cars.

## Logo

![The Logo window](../images/studio-logo.png)

The supplied emblems are **original drawings made for this project**. They show what is possible. To use your own:

1. Click **Logo**, then **Importer une image** (import an image). A simple, high-contrast image gives the best result.
2. Choose **Retirer le blanc** (remove white) for a transparent background, or **Monochrome** for a single colour.
3. Adjust the colours (four at most), the size and the placement.
4. Click **Appliquer le logo** (apply).

The image is converted on your computer and is not uploaded. If you share your configuration, make sure you are allowed to share that logo.

## Cockpit and Duo Sport

**Cockpit** creates pages that keep two gauges in place while the centre changes. There are six styles and eight panels:

| Panel | Content |
|---|---|
| Sport | Power, torque, temperatures, engine speed |
| xDrive | DSC state and transfer case, F series |
| Therm. | Oil, coolant, intake, particulate filter inlet |
| Turbo | Pressures, target, air mass |
| FAP | Particulate filter: regeneration, soot, pressure, distance |
| Inj. | Rail pressure and cylinder corrections |
| Chronos | Latest measured times, if speed is available |
| Accès | Shortcuts between panels, and back to the menu |

**Créer les huit pages** (create all eight pages) fills the whole project at once.

## Listes BMW: BMW lists

![The list editor](../images/studio-listes.png)

Lists appear in the car's original menu, with its look. You can create **six** and choose their measures, order and name. A list whose name uses
a non-Latin alphabet is drawn full screen by the app.

## Alertes: warnings

![Warnings](../images/studio-alertes.png)

For coolant, oil and boost: **Conserver** (keep) leaves the car's setting unchanged, **Activer** (enable) sends your threshold, **Désactiver**
(disable) switches the warning off after the import.

## Export to the car

![The export window](../images/studio-export.png)

First choose **the app installed in the car**. The export only contains the folder of that app, and your choice is kept for the next time.

| App | File on the stick | Contents |
|---|---|---|
| **CIC Studio** | `CFW_DATA/cic-studio-s2/screens.txt` | Everything: theme, styles, logos, panels and names |
| **Live Monitor** | `CFW_DATA/n57-monitor/screens.txt` | The same pages without styles, for 0.9.1 or later |

Each app only reads its own folder. If you use both, export twice.

| Button | Result |
|---|---|
| **Écrire sur la clé** (write to the stick) | The simplest: choose the stick and the folders are created for you (Chrome or Edge on a computer) |
| **screens.txt** | The file alone, to place yourself |
| **Télécharger le ZIP** (download the ZIP) | Extract it to the root of the stick. On Windows: right-click, **Properties**, **Unblock** first |

For CIC Studio, note the **eight-character code**. The car shows the same one after the import. **Vérifier sur le CIC** (check on the CIC) helps you compare.

The import replaces **all** pages and all lists in the car. To add a page, keep your complete project and export the whole of it.

**Importer** opens a `screens.txt`, a ZIP or a theme again. **Do not save** the file with the Live Monitor editor: it removes styles and logos.

**Code** shows the `screens.txt` file for editing by hand. **Vérifier** (check) reports errors before you apply it.

## Chronos: time your runs

![Analysis of a session](../images/studio-chronos.png)

1. In the car, parked, switch on **CSV logging** in Settings.
2. Drive on a **closed circuit**.
3. Parked again, choose **Export logs to USB**.
4. In the editor, open **Chronos > Importer CSV** and choose the `session-*.csv` files.

You get:

- 0-100, 100-200, 80-120 and 0-200 km/h times, and a custom range (**Plage personnalisée**);
- braking, distances and longitudinal g-force;
- speed and g-force curves, run by run;
- a CSV export of the results, without position;
- **Ajouter au CIC** (add to the CIC): a page with your results, fixed until the next export.

G-force is calculated from speed. It is not a sensor reading.

## Limits

| Limit | Value |
|---|---|
| Pages | 8 |
| Elements per page | 12, including 2 gauges |
| BMW lists | 6 |
| Different logo drawings | 8, with 4 colours at most |
| File size | 96 KB, of which 16 KB excluding letter shapes |
| Theme | 1 for the whole project |

The editor warns you before you exceed them.
