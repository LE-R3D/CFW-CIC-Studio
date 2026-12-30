# CIC Studio

Vos propres écrans de conduite sur le BMW CIC : cadrans, barres, courbes et listes, dessinés sur un ordinateur puis affichés dans la
voiture avec les valeurs du moteur en direct.

![Trois écrans : Carbone, Horizon et Nuit](docs/images/ecrans.png)

*Images produites sur ordinateur, avec des valeurs simulées.*

> **Projet expérimental et non officiel**, sans lien avec BMW. CIC Studio adapte
> [BMW CIC Live Monitor](https://github.com/josemalm32/cic-live-monitor) 0.9.1 de josemalm32, sans être une version officielle de ce projet.
> **Usage non commercial uniquement** (voir [Licence](#licence)).

## Contenu

| Dossier | Rôle |
|---|---|
| [`studio/`](studio) | L'éditeur d'écrans : une page web qui s'ouvre dans le navigateur, même hors ligne |
| [`plugin/`](plugin) | L'application du CIC, qui lit les valeurs et dessine les écrans |
| [`outils/`](outils) | Vérification, compilation et simulation sur ordinateur |
| [`docs/`](docs) | Guides, dont [comment fonctionne ce dépôt GitHub](docs/guide-github.md) |

L'historique complet des versions est dans [`plugin/docs/CHANGELOG.md`](plugin/docs/CHANGELOG.md).

## Ce qu'il faut

- Un **CIC HIGH** avec `REMOTE_HMI` actif.
- **[CFW](https://github.com/josemalm32/cic-plugin-framework) 0.12.0** de josemalm32, à installer d'abord. Il n'est pas fourni ici.
- Une clé USB en FAT32.

Le module **lit** les calculateurs. Il n'écrit, ne code et n'efface rien dans la voiture.

## Installer

1. Prenez `CIC-Studio-<version>.zip` dans la page **Releases** et extrayez-le à la racine de la clé. Vous devez y voir `plugins/cic-studio-s2/`.
2. Voiture à l'arrêt, CIC démarré, insérez la clé.
3. Ouvrez **Settings > CFW**, puis la gestion des applications, et installez **CIC Studio**.
4. Ouvrez **Vehicle Information > CIC Studio**.

## Dessiner ses écrans

![L'éditeur](docs/images/editeur.png)

1. Ouvrez `CIC-Studio-<version>.html` (page **Releases**) dans un navigateur.
2. Composez vos pages, puis **Exporter USB**.
3. Dans la voiture : **Réglages > Importer les écrans depuis l'USB**.

## État des essais

Chaque version passe des tests automatiques et une simulation du processeur du CIC. Une simulation n'est pas un essai dans une voiture :
la fluidité et les valeurs dépendent du véhicule. Faites le premier essai à l'arrêt, et ne réglez rien en conduisant.

## Signaler un problème

Ouvrez l'onglet **Issues**, puis **New issue**, et remplissez le formulaire. **Retirez d'abord le numéro de châssis (VIN) des photos et la
position GPS des journaux CSV.**

## Compiler

```bash
sudo apt-get install -y gcc gcc-14-sh4-linux-gnu libc6-dev-sh4-cross nodejs
bash outils/verifier.sh
```

Le script lance tous les tests, compile le module (`plugin/out/`) et assemble l'éditeur (`out/CIC-Studio.html`).

## Licence

[PolyForm Noncommercial 1.0.0](LICENSE.md), comme Live Monitor et CFW dont ce projet dérive. Vous pouvez l'utiliser, le modifier et le
partager gratuitement. La vente, l'installation payante et l'ajout à un produit payant demandent l'accord de
[josemalm32](https://github.com/josemalm32). Attributions et éléments tiers : [NOTICE.md](NOTICE.md).

BMW, M et xDrive sont des marques de BMW AG, citées seulement pour indiquer la compatibilité.

---

**English.** CIC Studio is an unofficial, noncommercial adaptation of josemalm32's BMW CIC Live Monitor 0.9.1: a browser editor for your own
driving screens and the CIC HIGH app that shows them. It needs CFW 0.12.0 and only reads from the car. Issues in English are welcome.
