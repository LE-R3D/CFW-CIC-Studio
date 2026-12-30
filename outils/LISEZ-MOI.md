# Outils

- `verifier.sh` : tous les tests, la compilation du module et l'assemblage de l'éditeur.
- `sdk/` : le SDK public de CFW 0.12.0 (josemalm32, PolyForm Noncommercial 1.0.0), dans la version exacte exigée par le module.
- `cle-verification/` : CFW-CIC-USB-CHECK, la [clé qui contrôle un CIC sans rien installer](../docs/fr/cle-verification.md). `construire.py` l'assemble avec deux programmes
  pris dans [`CFW-0.12.0-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.0/CFW-0.12.0-usb.zip), qui ne sont pas dans ce dépôt ; `test_cle.py` lance le vrai script sur un CIC imité.
- `bin/gcc` : lance le vrai `gcc` en remplaçant `-std=c99` par `-std=gnu99`, dont les tests ont besoin sous Linux.
- `banc/` : un petit hôte qui charge le vrai `app.so` dans un processeur SH4 simulé (`qemu-user`) avec une voiture simulée.
- `banc/charge/` : compte les instructions demandées au processeur, pour l'[étude de charge](../docs/fr/charge.md). `mesurer.sh` explique sa préparation.

`banc/mk3.sh` attend le SDK dans `/tmp/sdk` et les sources de [LVGL 8.3.11](https://github.com/lvgl/lvgl/tree/v8.3.11) dans `/tmp/w/lv`.
Les temps mesurés sur ce banc ne valent rien pour un vrai CIC.
