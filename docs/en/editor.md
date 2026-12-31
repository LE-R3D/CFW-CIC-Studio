# CIC Studio HTML editor guide

[Français](../fr/editeur.md) · [Back to the start page](../../README.en.md)

CIC Studio HTML is where you design your screens. It is **a single file** that you open in a recent browser, preferably on a computer.
Nothing to install, nothing is sent over the Internet, and it works offline.

The preview is drawn by **the same code as in the car**. The values are simulated.

> **The editor interface is in French only.** This guide gives each French button name in bold, with its meaning.

![The editor](../images/editeur.png)

**Contents**: [First screen](#your-first-screen-in-five-minutes) · [The window](#the-window) · [The three screens](#the-three-screens) · [Engine](#choose-your-engine) ·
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

CIC Studio is not in the car yet? Run the [CFW-CIC-USB-CHECK stick](check-stick.md) first, then follow the [installation](installation.md).

## The window

| Area | Content |
|---|---|
| Top | **Éditeur** (editor) or **Chronos** (timing), **Aide** (help), **Importer** (open a project), **Exporter USB** |
| Second row | Engine, **Par défaut** (default), **Écran 1** or **Écran 2** (screen 1 or 2), then **Pages**, **Listes BMW** (BMW lists), **Alertes** (warnings), undo, redo, **Code** |
| Left | The measures you can add, and the elements **Courbe** (chart), **Régime** (rev bar) and **Texte** (text) |
| Centre | The preview, the choice of rendering, the style buttons and the strip of pages |
| Right | **Propriétés**: properties of the selected page or element |

Above the preview you choose the screen size (**1280 × 480** or **800 × 480**), the grid, animated values and full screen.

Below the preview there are three renderings:

- **0.9.1**: what BMW CIC Live Monitor would show, without styles;
- **Sans thème** (no theme): CIC Studio with a style per element;
- **Avec thème** (with theme): the full rendering, the one you normally use.

Shortcuts: **Ctrl + Z** undoes, **Ctrl + Y** redoes. The search box above the measures finds one by its name (in French).

**Aide** (help) contains a reminder of how to use the editor, the licences and the **Version hors ligne** button (offline version), which saves the
editor as a single file to keep or pass on.

The project is saved automatically in the browser. Clearing the browser data deletes it, so keep a copy with **Exporter USB**.

## The three screens

The app keeps **three complete screens**, each with its own pages, BMW lists and theme: one for the road and one for the track, for instance. The
editor prepares all three without changing project. The car needs **CIC Studio 0.9.20** or later.

![The choice between the three screens](../images/studio-trois-ecrans.png)

| Editor | Car | File | Supplied with the app |
|---|---|---|---|
| **Par défaut** | Default | `screens-default.txt` | M Sport blue |
| **Écran 1** | Screen 1 | `screens.txt` | M Sport blue, to be replaced by yours |
| **Écran 2** | Screen 2 | `screens-2.txt` | M Sport amber |

1. Choose the screen at the top of the editor. Whatever you change belongs to the screen in front.
2. Use **Exporter USB** once: the three files go together, in `CFW_DATA/cic-studio-s2/`.
3. In the car, import once, then choose the screen in **Settings > Screens**.

- **Undo** and **redo** act on the screen in front.
- The **warnings** (Alertes) are common to the three screens: they are thresholds of the car.
- **Modèles** (templates) copies one screen into another, or brings back the one supplied with the app.
- A project made with an earlier version stays in screen 1, and in screen 2 if it had one.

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
| Complete projects | Your other screens, to copy, then M Sport bleu (blue), M Sport ambre (amber), Carbone, Horizon, Nuit: six ready-made pages |
| Duo Sport | One page with two large gauges, power and torque |
| BMW 535d xDrive | Sport, FAP (particulate filter), Turbo, Injecteurs (injectors) |
| Adaptés au profil | Pages made for the engine you chose: Sport, Quotidien (daily), Valeurs (values), FAP, Turbo, Courbes (charts), Injecteurs |
| Live Monitor | The built-in pages of the original project: Conduite (driving), Moteur (engine), FAP, Courbes |
| Page vide | Empty page, to start from scratch |

**Rétablir M Sport bleu, d'origine** (the one supplied with the app, amber for screen 2) and **Rétablir les 4 pages 535d** (restore the four 535d pages) bring back starting
pages. A complete project replaces yours; the other templates are added after the current page. Undo takes you back.

## Elements and measures

Click a measure, or drag it onto the preview. An N57 offers 28:

- **Principales** (main): engine speed, boost, power, torque, accelerator;
- **Températures**: coolant, oil, intake air, exhaust gas;
- **Air et turbo**: intake pressure, target, atmospheric pressure, air mass;
- **Injection**: rail pressure, target, injected quantity;
- **Filtre à particules** (particulate filter): soot, ash, regeneration, distance, temperature, differential pressure;
- **Cylindres**: corrections 1 to 6.

Petrol engines have their own measures, such as ignition timing or throttle, when their ECU provides them.
**Experimental, after 0.9.22, not tried in a car yet:** battery voltage exists for almost every engine, and lambda before the particulate filter for 26 diesel ECUs. Version 0.9.22 and older turn down a whole file that has the battery.

Each measure can be shown in several ways:

| Display | Use |
|---|---|
| **Cadran** (gauge) | Needle and scale |
| **Valeur** (value) | The number alone |
| **Barre** (bar) | Horizontal fill |
| **Courbe** (chart) | Change over time, up to 3 measures together |
| **Régime** (rev bar) | Engine speed bar that flashes near the red zone |
| **Texte** (text) | A free title |

A page accepts **one chart** and **one rev bar** only, and at most two gauges. Elements cannot overlap.

Drag an element to place it, and pull its corners to resize it. **Position et dimensions** gives exact numbers, on a grid of 12 columns and 6 rows. **Dupliquer** (duplicate) and **Supprimer** (delete) are at the
bottom.

In **Propriétés** (properties):

- **Nom affiché** (displayed name): your own name in English, French, German, Russian, Arabic, Chinese, Japanese… ([how it works](fonts.md)). Leave it empty for the usual
  name, which the car translates. **Utiliser ce nom partout** applies it to every page and every list.
- **Nom en décélération** (name when slowing down): for power and torque, the name shown when you lift off.
- **Affichage** (display): turns the element into a gauge, value, bar or chart without creating it again.
- **Échelle personnalisée** (custom scale): minimum and maximum.
- **Zones de couleur** (colour zones): start of the high zone and of the red zone. For engine speed this is where the bar flashes.
- **Courbe** (chart): up to three measures (**Série 1, 2, 3**), each with its own name; **Graduations et échelles réglables** (adjustable scales); 30
  seconds, 1, 2, 3 or 5 minutes; numbers shown or not, and their size; one scale per measure: **Automatique** (follows the values), **Complète**
  (full) or **Personnalisée** (custom).
- **Hauteur des courbes** (height of the curves) and **Épaisseur du trait** (line thickness), since 0.9.16: make the curves bigger inside their
  chart, 30 to 95 % of its height and 1 to 8 pixels, and leave the rest of the page alone. The scale then closes in on the values; a measure with a
  custom scale keeps it. **Taille d'origine** goes back.

## Design: style one element

**Double-click** an element, or use the **Design** button.

![The Design window](../images/studio-design.png)

| Tab | Settings |
|---|---|
| **Couleurs** (colours) | Start, middle and end of the scale, highlights and marks, value, name and unit |
| **Cadran** (gauge) or **Barre** (bar) | Eight shapes: Style habituel (usual), Blocs (blocks), Ruban (ribbon), Double filet (twin lines), Traits fins (thin lines), Perles (beads), Croissant (crescent), Inclinés (slanted); width, bezel, glow, numbers |
| **Aiguille** (needle) | Wide point with shadow, or thin line |
| **Texte** (text) | Name, and the size of the value, name and unit, each from 40 to 250 % |
| **Cadre** (frame) | No frame, thin outline or tinted background |

The **Niveau simulé** slider (simulated level) moves the value up and down so you can judge the result.

**Appliquer à** (apply to) sets the scope: this element, the same type on the page, or the same type in the whole project.

Ready-made palettes: Braise (ember), Glacier, Rubis (ruby), Émeraude (emerald), Violet, Platine (platinum), Motorsport. **Comme le thème** (same as
theme) undoes a single setting; **Modifier le thème** opens the shared settings.

### Design without a theme

With the **Sans thème** rendering, Design offers other, more detailed settings. They are kept apart from those of the theme.

| Tab | Settings |
|---|---|
| **Styles** (at the top) | Sport CIC, Sport Plus, Classique (classic), Alpin (alpine), Piste (track), Épure (minimal) |
| **Cadran** (gauge) | Eight shapes: Segments biseautés (bevelled segments), Ruban (ribbon), Traits classiques (classic lines), Barrettes (short bars), Double arc, Perles (beads), Croissant (crescent), Inclinés (slanted); opening from 180 to 270°; thickness; 3 to 8 divisions and 2 to 5 subdivisions; open, solid or metallic base; rim; fixed or progressive lighting |
| **Couleurs** (colours) | Single colour, gradient or three zones, with a midpoint; colour of the marks, value, label and background |
| **Aiguille** (needle) | Outer tip, tapered, straight or short marker; colour, width, reach |
| **Texte** (text) | Montserrat, narrow (Étroit) or segmented (Segments) numerals; sizes; scale numbers hidden, compact or large; centre with the unit, the value or both; label hidden, standard or in capitals |
| **Cadre** (frame) | None, square, rounded, top stripe or left stripe |

- **Mémoriser** (remember) keeps this style in the browser, one per type of element. **Rappeler** (recall) applies it again, even in another project.
- **Style d'origine** (original style) removes all these settings.

With the **0.9.1** rendering, Design only offers the colour (eight ready-made or your own) and the scale: that is all Live Monitor can show.

## Thème: style every page

A theme changes the whole project at once. There are three bases: **Carbone** (orange), **Horizon** (blue) and **Nuit** (night, dark).

![The Theme window](../images/studio-theme.png)

| Tab | Settings |
|---|---|
| **Couleurs** (colours) | Seven palettes, or your own colours: scale, titles and active tab, highlights and marks |
| **Fond** (background) | Anthracite, Bleu nuit (midnight blue), Noir (black), Brun (brown), Vert sombre (dark green), Bordeaux, or two colours of your own; smooth gradient or woven carbon |
| **Cadrans** (gauges) | Bezel, ring width, glow, needle |
| **Nuit** (night) | The night mode theme: **Ambre automatique** (automatic amber), or **Personnalisé** (custom) with its own tint, ring and glow. You then switch it on in the car |
| **Motricité** (drivetrain) | The drawing of the xDrive panel |
| **Récupération** (recovery) | How power and torque are shown when slowing down, see below |
| **Partage** (sharing) | **Télécharger** (download) the theme alone, **Ouvrir un fichier** (open a file) you received, or paste a code and **Utiliser le code** (use the code) |

An element styled in **Design** keeps its own colours when the theme changes. **Tout remettre comme le thème** (reset all to the theme) clears
them.

The list at the top left chooses the page shown, and the **Nuit** button next to it shows the night preview.

**Récupération** offers four ways to show a negative value when you lift off:

| Choice | Effect |
|---|---|
| **Zone** | A recovery zone fills up before zero |
| **Cadran entier** (whole gauge) | The arc starts again from zero in another colour |
| **Signe moins** (minus sign) | The value turns negative, the needle stays at zero |
| **Zéro** | Nothing goes below zero |

With the first two, the name becomes "Engine braking" for torque and "Recovery" for power. The colour can be blue, green, that of the theme or white.
**Décélération simulée** (simulated deceleration) lets you see the result.

The gauge at the bottom estimates how much work the CIC has to do. If it is high the page may be less smooth: use fewer large gauges.

## Motricité: the xDrive panel

![Settings of the xDrive drawing](../images/studio-motricite.png)

Choose the drivetrain (**xDrive**, **sDrive** or **Sans dessin**, no drawing), the engine shown (**L4**, **L6** or **V8**), the tint of the metal
(seven ready-made or your own), and whether **Consigne AV** is shown. That value is the torque requested for the front axle, not a measured torque.

![An xDrive panel in the editor](../images/studio-xdrive.png)

This panel also shows the DSC state and the transfer case protection, on recognised F series cars.

## Logo

![The Logo window](../images/studio-logo.png)

The supplied emblems are **original drawings made for this project**. They show what is possible. To use your own:

1. Click **Logo**, then **Importer une image** (import an image). A simple, high-contrast image gives the best result.
2. Choose **Retirer le blanc** (remove white) for a transparent background, or **Monochrome** for a single colour.
3. Adjust the colours, four at most. Blanc (white), Ambre (amber), Bleu (blue), Vert (green) and Rouge (red) change them at once; **Origine** goes
   back to the image.
4. Choose the **Emplacement** (placement): replace this logo, add it to this page, or create a Sport page with the logo. Set the **Taille du motif**
   (size).
5. **Texte sur 0.9.1** is the word shown instead of the logo in Live Monitor, which cannot draw pictures.
6. Click **Appliquer le logo** (apply).

The image is converted on your computer and is not uploaded. If you share your configuration, make sure you are allowed to share that logo.

## Cockpit and Duo Sport

**Cockpit** creates pages that keep two gauges in place while the centre changes. There are six styles and eight panels:

| Panel | Content |
|---|---|
| Sport | Power, torque, temperatures, engine speed |
| xDrive | F series: DSC state and transfer case. E series: front torque, target and clutch |
| Therm. | Oil, coolant, intake, particulate filter inlet |
| Turbo | Pressures, target, air mass |
| FAP | Particulate filter: regeneration, soot, pressure, distance |
| Inj. | Rail pressure and cylinder corrections |
| Chronos | Latest measured times, if speed is available |
| Accès | Shortcuts between panels, and back to the menu |

Click a panel to add it after the current page, or **Créer les huit pages** (create all eight pages) to fill the whole project.

**Duo Sport** adds a page with two large gauges, power and torque. The button appears with the **Sans thème** rendering; with a theme, use
**Modèles**.

## Listes BMW: BMW lists

![The list editor](../images/studio-listes.png)

Lists appear in the car's original menu, with its look. You can create **six** and choose their measures, order and name. The arrows next to a
measure move it up or down, and **Noms des mesures** (names of the measures) renames them. A list whose name uses
a non-Latin alphabet is drawn full screen by the app.

## Alertes: warnings

![Warnings](../images/studio-alertes.png)

For coolant, oil and boost: **Conserver** (keep) leaves the car's setting unchanged, **Activer** (enable) sends your threshold, **Désactiver**
(disable) switches the warning off after the import.

| Warning | Threshold |
|---|---|
| Liquide de refroidissement (coolant) | 80 to 130 °C |
| Huile moteur (oil) | 90 to 160 °C |
| Suralimentation (boost) | 0.5 to 4 bar |

The built-in pages and the lists show when a threshold is exceeded. These warnings do not replace the car's own warning lights.

## Export to the car

![The export window](../images/studio-export.png)

First choose **the app installed in the car**. The export only contains the folder of that app, and your choice is kept for the next time.

| App | File on the stick | Contents |
|---|---|---|
| **CIC Studio** | `CFW_DATA/cic-studio-s2/`: `screens-default.txt`, `screens.txt` and `screens-2.txt` | Everything: theme, styles, logos, panels and names |
| **Live Monitor** | `CFW_DATA/n57-monitor/screens.txt` | The same pages without styles, for 0.9.1 or later |

Each app only reads its own folder. If you use both, export twice.

The three screens are ticked. Untick those you do not want to send: the car then keeps its own. Live Monitor reads one file: choose the screen it gets. If the stick still has a file of an earlier export, the editor tells
you, because the car would import it too.

| Button | Result |
|---|---|
| **Écrire sur la clé** (write to the stick) | The simplest: choose the stick and the folders are created for you (Chrome or Edge on a computer) |
| **screens-default.txt**, **screens.txt**, **screens-2.txt** | The file alone, to place yourself without changing its name |
| **Télécharger le ZIP** (download the ZIP) | Extract it to the root of the stick. On Windows: right-click, **Properties**, **Unblock** first |

For CIC Studio, note the **eight-character code**. The car shows the same one after the import, in **Settings**, next to the configuration in use. Each screen has its code. **Vérifier
sur le CIC** (check on the CIC) shows this code and two reference examples, to tell the Live Monitor rendering from that of CIC Studio.

The import replaces **all** pages and all lists of the imported screen. To add a page, keep your complete project and export the whole of it.

**Importer** opens a `screens.txt`, a ZIP or a theme again. A single file replaces the screen in front; a ZIP with several files puts each one in its screen. **Do not save** the file with the Live Monitor editor: it removes styles and logos.

**Code** shows the file of the screen in front for editing by hand. **Vérifier** (check) reports errors before you apply it.

## Chronos: time your runs

![Analysis of a session](../images/studio-chronos.png)

1. In the car, parked, switch on **CSV logging** in Settings.
2. Drive on a **closed circuit**.
3. Parked again, choose **Export logs to USB**.
4. In the editor, open **Chronos > Importer CSV** and choose the `session-*.csv` files.

You get:

- 0-100, 100-200, 80-120 and 0-200 km/h times, and a custom range (**Plage personnalisée**);
- braking, distances and longitudinal g-force;
- speed and g-force curves, run by run, with the best time; **Voir le passage** (view the run) zooms in on it;
- **Exporter CSV**: the results of the selected session, without position;
- **CSV sans position**: a copy of the log without GPS coordinates, to use before sharing it;
- **Ajouter au CIC** (add to the CIC): a page with your results, fixed until the next export.

**Exemple CSV** shows the expected format, and **Effacer les sessions** (clear the sessions) empties the page. In the custom range, an end speed lower
than the start speed measures braking.

The car can also time your runs live: see [In the car](in-the-car.md#performance-live-timing).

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
