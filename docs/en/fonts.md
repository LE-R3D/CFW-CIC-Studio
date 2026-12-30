# Writing in Russian, Arabic, Chinese or Japanese

[Français](../fr/polices.md) · [Back to the home page](../../README.en.md)

![Pages with names in Russian, Arabic, Chinese and Japanese](../images/polices.png)

*The oil gauge named in Russian, Arabic, Chinese and Japanese. Pictures computed by the code of the app, not photos of the CIC.*

## In one minute

The fonts of the app only have Latin letters. For other scripts, **the editor draws each letter you use and puts these small pictures in
`screens.txt`**. There is **no font to install** and nothing changes in the BMW system.

```mermaid
flowchart LR
  A["You type a name<br/>in the editor"] --> B["The editor draws<br/>the missing letters"]
  B -->|"screens.txt"| C["CIC Studio keeps<br/>these pictures"]
  C --> D["The page shows them<br/>at the size you want"]
```

## How to use it

1. In the editor, select an element and type your text in **Nom affiché** (displayed name).
2. Export for **CIC Studio**, version **0.9.9 or later**.
3. In the car: **Settings > Import screens from USB**.

You can name elements, curves, the rows of a panel, pages and lists. The language of the CIC does not matter.

## How each script is handled

| Script | What the editor does | Font used on Windows | Average weight of each different letter |
|---|---|---|---|
| English, French, German | Nothing: the app already has these letters | Barlow, with a theme | 0 |
| Russian | Draws each letter | Segoe UI | 0.3 KB |
| Arabic | Picks the joined form of each letter, then lays the text out from right to left | Segoe UI | 0.25 KB |
| Japanese | Draws each sign, in its Japanese variant if the name has kana | Yu Gothic or Meiryo | 0.55 to 0.7 KB |
| Chinese | Draws each ideogram, in its simplified variant | Microsoft YaHei | 0.7 KB |

A letter used ten times is stored once. The drawing comes from the fonts of **the device on which you make the project**, so it can differ a
little from one computer to another. An imported file keeps its drawings.

## In the lists

The BMW menu writes with its own font, which may lack these letters. A list that has some works like this:

- in the BMW menu it has a **title in Latin letters**, which you choose in the editor (**Titre dans le menu BMW**);
- once open, **CIC Studio draws it on the whole screen**. The wheel scrolls, a press shows the maximums, **BACK** returns.

Lists in Latin letters are still real BMW lists.

## Limits

| Limit | Value |
|---|---|
| Different letters in a project | 320, or about 120 ideograms, which are heavier |
| Length of a name | 95 bytes: about 47 Russian letters, 31 Arabic letters or 31 Chinese or Japanese signs |
| Size of the file | 96 KB, of which 16 KB without the drawings of the letters |

- **CIC Studio only.** Live Monitor cannot show these letters. The editor leaves them out of the export for Live Monitor.
- **Your names only.** The settings, the units and the usual names follow the language of the app, one of eight chosen in Settings.
- **Very large sizes.** The letters are drawn at 32 pixels. Enlarged a lot, they get a little blurred.
- **Signs shared by Chinese and Japanese.** One drawing is kept for each sign in a project.
- **Arabic.** Short vowels (diacritics) are removed. Write numbers with 0 to 9: up to and including version 0.9.14, Eastern digits (٠ to ٩)
  appear in reverse order.
- **Hindi, Thai and similar scripts.** Their combined signs are not handled properly.

## Common problems

| What you see | Likely cause |
|---|---|
| Import refused: unknown word, file too large or line out of place | The module is too old, or the file was imported in Live Monitor |
| Squares instead of letters in the editor | The computer has no font for that script: add the language in Windows |
| "Trop de lettres différentes" (too many different letters) on export | Shorten or remove some names |

## What was checked

The automatic tests draw names in seven languages, with and without a theme, at both screen widths, and the module built for the CIC was
tried in simulation. **The owner of the test car has seen these
scripts displayed on their CIC** (30 December 2026).

Format of the `#L3G` and `#L3L` lines: [`plugin/docs/screens.md`](../../plugin/docs/screens.md#names-and-sizes-since-098).
