# CIC Studio

**Français** · [English](README.en.md)

Vos propres écrans de conduite sur le BMW CIC : cadrans, barres, courbes et listes, dessinés sur un ordinateur puis affichés dans la
voiture avec les valeurs du moteur en direct.

![Trois écrans : Carbone, Horizon et Nuit](docs/images/ecrans.png)

*Images produites sur ordinateur, avec des valeurs simulées.*

> **Projet expérimental et non officiel**, sans lien avec BMW. CIC Studio adapte
> [BMW CIC Live Monitor](https://github.com/josemalm32/cic-live-monitor) 0.9.1 de josemalm32, sans être une version officielle de ce projet.
> **Usage non commercial uniquement** (voir [Licence](#licence)).
>
> ⚠️ **Vous l'installez et l'utilisez sous votre seule responsabilité.** Les auteurs ne répondent d'aucun dommage, dans les limites permises
> par la loi. Lisez l'[avertissement](docs/fr/avertissement.md) avant de commencer.

## Documentation

| Guide | Vous y trouverez |
|---|---|
| [Véhicules testés et compatibles](docs/fr/vehicules.md) | La voiture d'essai, et comment vérifier la vôtre |
| [CFW-CIC-USB-CHECK, la clé de vérification](docs/fr/cle-verification.md) | Une clé USB qui contrôle la compatibilité du CIC sans rien installer |
| [Installation](docs/fr/installation.md) | Toutes les étapes, les réglages et les problèmes courants |
| [Guide de l'éditeur HTML](docs/fr/editeur.md) | Chaque fonction, avec des captures |
| [Russe, arabe, chinois, japonais](docs/fr/polices.md) | Comment ces écritures arrivent sur le CIC, et leurs limites |
| [Dans la voiture](docs/fr/dans-la-voiture.md) | Les commandes, les listes, les chronos en direct et tous les réglages |
| [Comment le projet fonctionne](docs/fr/fonctionnement.md) | Les briques, le trajet des données, la sécurité |
| [Charge sur le CIC et optimisations](docs/fr/charge.md) | L'étude de la version 0.9.14, et comment ménager le CIC |
| [Avertissement](docs/fr/avertissement.md) | Vos responsabilités et les limites de celles des auteurs |
| [Objectifs à venir](docs/fr/objectifs.md) | Navigation dans l'affichage tête haute et CIC Studio à l'écran |

## Véhicules

**Testé dans une seule voiture** : BMW 535d xDrive Touring (F11) de 2012, moteur N57, CIC HIGH. Les autres séries E et F avec un CIC HIGH
et un moteur reconnu **devraient** convenir, sans essai à ce jour. [Vérifier la vôtre](docs/fr/vehicules.md),
ou laisser la [clé de vérification](docs/fr/cle-verification.md) contrôler le CIC.

## Ce que permet l'éditeur

| | |
|---|---|
| ![Modèles](docs/images/studio-modeles.png) | ![Design](docs/images/studio-design.png) |
| **Modèles** prêts à l'emploi, adaptés au moteur | **Design** : formes, couleurs et tailles de chaque élément |
| ![xDrive](docs/images/studio-xdrive.png) | ![Logo](docs/images/studio-logo.png) |
| **Volet xDrive** pour les séries F et des séries E | **Logo** : importez votre image |

L'éditeur prépare **trois écrans complets**, que la voiture importe ensemble : Par défaut, Écran 1 et Écran 2. [Les trois écrans](docs/fr/editeur.md#les-trois-écrans)

Les emblèmes affichés sont des dessins originaux du projet.

## Contenu

| Dossier | Rôle |
|---|---|
| [`studio/`](studio) | L'éditeur d'écrans : une page web qui s'ouvre dans le navigateur, même hors ligne |
| [`plugin/`](plugin) | L'application du CIC, qui lit les valeurs et dessine les écrans |
| [`outils/`](outils) | Vérification, compilation et simulation sur ordinateur |
| [`docs/`](docs) | Guides, dont [comment fonctionne ce dépôt GitHub](docs/guide-github.md) |

L'historique complet des versions est dans [`plugin/docs/CHANGELOG.md`](plugin/docs/CHANGELOG.md).

## Ce qu'il faut

- Un contrôle avec la **[clé de vérification](docs/fr/cle-verification.md)**, avant toute installation.
- Un **CIC HIGH** avec `REMOTE_HMI` actif.
- La version de `HmiMain`, le programme d'affichage du CIC, **vérifiée par vous-même** : la clé ne la lit pas. [Pourquoi](docs/fr/cle-verification.md#ce-que-vous-devez-vérifier-vous-même)
- **[CFW](https://github.com/josemalm32/cic-plugin-framework) 0.12.5** de josemalm32, à installer d'abord. Il n'est pas fourni ici : [`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip).
- Pour le retirer un jour : [`CFW-Uninstaller-0.12.5.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-Uninstaller-0.12.5.zip), du même auteur.
- Une clé USB en FAT32.

Le module **lit** les calculateurs. Il n'écrit, ne code et n'efface rien dans la voiture.

## En bref

1. **Vérifiez d'abord votre voiture** avec `CFW-CIC-USB-CHECK-<version>.zip`, sur une clé USB vide. Elle n'installe rien et écrit un rapport : continuez
   s'il répond « compatible ». [Clé de vérification](docs/fr/cle-verification.md)
2. Activez `REMOTE_HMI`, installez [CFW](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip), puis `CIC-Studio-<version>.zip` depuis une clé USB. [Étapes détaillées](docs/fr/installation.md)
3. Dessinez vos pages dans `CIC-Studio-<version>.html`, puis **Exporter USB**. [Guide de l'éditeur](docs/fr/editeur.md)
4. Dans la voiture : **Vehicle Information > CIC Studio > Réglages > Importer les écrans depuis l'USB**.

> ⚠️ **Mise à jour :** désinstallez CIC Studio **avant toute nouvelle mise à jour**, et redémarrez le CIC **après chaque désinstallation**.
> [La marche à suivre](docs/fr/installation.md#mettre-à-jour-désinstaller)

![L'éditeur](docs/images/editeur.png)

## État des essais

Chaque version passe des tests automatiques et une simulation du processeur du CIC. Une simulation n'est pas un essai dans une voiture :
la fluidité et les valeurs dépendent du véhicule. Faites le premier essai à l'arrêt, et ne réglez rien en conduisant.

## Signaler un problème

Pour un problème d'installation ou dans la voiture, passez d'abord la [clé de vérification](docs/fr/cle-verification.md) : son rapport répond souvent à la
question, et le formulaire le demande.

Ouvrez l'onglet **Issues**, puis **New issue**, et remplissez le formulaire. **Retirez d'abord le numéro de châssis (VIN) des photos et la
position GPS des journaux CSV.**

Pour une faille de sécurité, suivez plutôt [SECURITY.md](SECURITY.md).

## Compiler

```bash
sudo apt-get install -y gcc gcc-14-sh4-linux-gnu libc6-dev-sh4-cross mksh nodejs
bash outils/verifier.sh
```

Le script lance tous les tests, compile le module (`plugin/out/`) et assemble l'éditeur (`out/CIC-Studio.html`).

## Remerciements

Un grand merci à **[josemalm32](https://github.com/josemalm32)**. CIC Studio n'existerait pas sans ces projets, partagés librement :

- **[CFW](https://github.com/josemalm32/cic-plugin-framework)**, qui permet d'ajouter des applications au CIC ;
- **[BMW CIC Live Monitor](https://github.com/josemalm32/cic-live-monitor)**, le projet dont CIC Studio est l'adaptation : lecture du moteur, 85 profils,
  pages et premier éditeur ;
- **[xDrive](https://github.com/josemalm32/cic-xdrive)** et **[BMW Diagnostics](https://github.com/josemalm32/cic-bmw-diagnostics)**, dont viennent les
  informations du volet xDrive ;
- **[Android Auto pour CIC](https://github.com/josemalm32/bmw-cic-androidauto)**, qui fonctionne à côté de CIC Studio dans la voiture d'essai.

Si CIC Studio vous plaît, mettez aussi une étoile à ces projets. josemalm32 n'a pas participé à cette adaptation et n'en est pas responsable :
signalez les problèmes de CIC Studio ici, pas dans ces dépôts.

## Licence

[PolyForm Noncommercial 1.0.0](LICENSE.md), comme Live Monitor et CFW dont ce projet dérive. Vous pouvez l'utiliser, le modifier et le
partager gratuitement. La vente, l'installation payante et l'ajout à un produit payant demandent l'accord de
[josemalm32](https://github.com/josemalm32). Attributions et éléments tiers : [NOTICE.md](NOTICE.md).

BMW, M et xDrive sont des marques de BMW AG, citées seulement pour indiquer la compatibilité.
