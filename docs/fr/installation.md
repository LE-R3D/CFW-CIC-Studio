# Installation

[English](../en/installation.md) · [Retour à l'accueil](../../README.md)

L'installation se fait en quatre temps : **vérifier la voiture avec la [clé de vérification CFW-CIC-USB-CHECK](cle-verification.md)**, la préparer, installer **CFW** (la base qui permet d'ajouter des applications), puis installer
**CIC Studio**. L'éditeur, lui, ne s'installe pas : c'est une page web.

> **Avant de commencer.** Vous modifiez le logiciel d'un autoradio, sous votre seule responsabilité : lisez l'[avertissement](avertissement.md). Restez à l'arrêt et évitez toute coupure de courant : branchez une alimentation
> stable sur la batterie ou, dehors seulement, laissez tourner le moteur. Ne coupez pas le contact et ne retirez pas la clé pendant l'opération.

## 1. Ce qu'il faut

| Élément | Où le trouver |
|---|---|
| Un CIC HIGH compatible | À contrôler d'abord avec la clé de vérification, étape 2 |
| `CFW-CIC-USB-CHECK-<version>.zip` | Page [Releases](https://github.com/LE-R3D/CFW-CIC-Studio/releases) de ce dépôt |
| `REMOTE_HMI` actif | À coder une fois, voir l'étape 3 |
| Deux clés USB en **FAT32** | Une pour la vérification, une pour l'installation. Ou une seule, vidée entre les deux |
| [`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip) | [CFW de josemalm32](https://github.com/josemalm32/cic-plugin-framework) |
| `CIC-Studio-<version>.zip` | Page [Releases](https://github.com/LE-R3D/CFW-CIC-Studio/releases) de ce dépôt |
| `CIC-Studio-<version>.html` | Même endroit. C'est l'éditeur, pour l'ordinateur |

## 2. Vérifier la voiture avant d'installer

**Ne sautez pas cette étape.** La [clé de vérification](cle-verification.md) contrôle le CIC, la place libre, les autres plugins et l'affichage. Elle
n'installe rien.

1. Extrayez `CFW-CIC-USB-CHECK-<version>.zip` à la racine d'une clé **vide**.
2. À l'arrêt, CIC complètement démarré, insérez la clé et attendez que le CIC redémarre.
3. Ouvrez `RAPPORT-001.TXT` sur un ordinateur :

| Résultat | Que faire |
|---|---|
| **COMPATIBLE** | Passez à l'étape 3 |
| **A CONFIRMER** | Suivez l'indication du rapport. En cas de doute, demandez avant d'installer |
| **INCOMPATIBLE EN L'ETAT** | N'installez pas. Corrigez ce que le rapport indique, puis recommencez |
| Pas de redémarrage ou pas de rapport | [Pas de conclusion](cle-verification.md#si-le-cic-ne-redémarre-pas) : n'installez pas encore |

La clé ne contrôle ni `REMOTE_HMI`, ni la version de `HmiMain`, ni le moteur : [c'est à vous de le faire](cle-verification.md#ce-que-vous-devez-vérifier-vous-même).

Gardez ce rapport : il est demandé si vous ouvrez une **Issue** sur la voiture ou l'installation.

## 3. Activer `REMOTE_HMI`

Avec votre logiciel de codage BMW habituel, dans le CIC, réglez `REMOTE_HMI` sur `aktiv`. C'est l'étape la plus technique : si vous
n'avez jamais codé de voiture, faites-vous aider. CIC Studio ne fait pas ce codage lui-même.

## 4. Installer CFW

Passez à l'étape 5 si **Settings > CFW** existe déjà dans la voiture.

**CFW est déjà là, dans une version plus ancienne ?** Ces mêmes étapes le mettent à jour. Ne le désinstallez pas avant : le désinstallateur, tel qu'il est fourni,
efface aussi les applications avec leurs écrans et leurs réglages. CIC Studio demande CFW 0.12.0 ou plus récent.

1. Extrayez **tout** le contenu de [`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip) à la racine de la clé. Vous devez voir `copie_scr.sh` et le dossier `CFW/`.
2. Contact mis, attendez que le CIC soit complètement démarré, puis insérez la clé.
3. Un écran d'avancement s'affiche. Laissez faire : le CIC redémarre seul s'il a changé quelque chose.
4. Après le redémarrage, vérifiez que **Settings > CFW** est présent.

Le résultat est écrit sur la clé dans `CFWINSTALL.TXT` :

| Ligne | Signification |
|---|---|
| `APP_INSTALLED` | Application ajoutée |
| `APP_UPDATED` | Application mise à jour |
| `APP_SAME` | Déjà à jour |
| `APP_KEPT` | Version du CIC conservée |
| `APP_REMOVED_BY_USER` | Vous l'aviez retirée, elle n'est pas remise |
| `APP_NEEDS_CFW` | Il faut une version plus récente de CFW |

## 5. Installer CIC Studio

> **Une version est déjà installée ?** Désinstallez-la et redémarrez le CIC avant de continuer : [mettre à jour](#mettre-à-jour-désinstaller).

1. Extrayez `CIC-Studio-<version>.zip` à la racine de la clé. Vous devez voir **`plugins/cic-studio-s2/`**, et non un dossier dans un autre.
   Sous Windows, si l'extraction est refusée : clic droit sur le ZIP, **Propriétés**, cochez **Débloquer**, puis **OK**.
2. Insérez la clé, voiture à l'arrêt et CIC démarré.
3. Ouvrez **Settings > CFW > Install and manage apps** et choisissez **+ CIC Studio**. Attendez la fin de **Working...**
4. Ouvrez **Vehicle Information > CIC Studio**, puis **Lancer CIC Studio**. La version est écrite tout en bas de **Réglages**, ouvert depuis ce menu.

> **« + CIC Studio » n'apparaît pas ?** Après l'installation ou la mise à jour de CFW, le CIC peut mettre un moment à voir la clé. Laissez-la branchée, revenez en
> arrière avec **Back**, puis rouvrez **Install and manage apps**, plusieurs fois s'il le faut.

Au premier lancement, l'écran fourni est affiché. Vous pouvez changer de configuration dans **Réglages**, ou importer la vôtre.

## 6. Importer vos écrans

1. Dans l'éditeur, faites **Exporter USB** ([guide complet](editeur.md#exporter-vers-la-voiture)). Choisissez **CIC Studio**. [Les trois écrans](editeur.md#les-trois-écrans) doivent être dans
   `CFW_DATA/cic-studio-s2/` : `screens-default.txt`, `screens.txt` et `screens-2.txt`.
2. Dans la voiture : **CIC Studio > Réglages > Importer les écrans depuis l'USB**.
3. Comparez le code de huit caractères affiché dans **Réglages**, à côté de la configuration utilisée, avec celui de l'éditeur. S'il est identique, c'est le bon fichier.
4. Passez d'un écran à l'autre dans **Réglages > Configuration** : Par défaut, Écran 1 ou Écran 2.

Un fichier qui contient une erreur ne change rien : la voiture indique la ligne et la raison.

## 7. Utiliser et régler l'application

Les commandes, les listes, les chronos en direct et tous les réglages sont expliqués dans [Dans la voiture](dans-la-voiture.md).

## Mettre à jour, désinstaller

> ⚠️ **Deux règles importantes**
>
> 1. **Désinstallez CIC Studio avant toute nouvelle mise à jour.** N'installez pas une version par-dessus une autre.
> 2. **Redémarrez le CIC après chaque désinstallation**, avant d'installer quoi que ce soit.

**Mettre à jour CIC Studio**

1. Dans la voiture : **Settings > CFW > Install and manage apps**, **CIC Studio**, puis **Options > Remove**.
2. **Redémarrez le CIC.** Si CFW ne propose pas de le faire, coupez le contact, verrouillez la voiture et attendez qu'il s'éteigne complètement,
   puis remettez le contact.
3. Une fois le CIC démarré, refaites l'[étape 5](#5-installer-cic-studio) avec le nouveau ZIP.

Vos écrans importés et vos réglages sont dans un dossier à part, que **Remove** garde : vous les retrouvez après la mise à jour. Par prudence, gardez aussi
votre projet sur l'ordinateur.

**Désinstaller**

- **CIC Studio** : les étapes 1 et 2 ci-dessus.
- **CFW** : utilisez [`CFW-Uninstaller-0.12.5.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-Uninstaller-0.12.5.zip), fourni par josemalm32. Il redémarre le CIC. Tel qu'il est fourni, il efface aussi les applications avec leurs
  écrans et leurs réglages ; sa documentation explique comment les garder.

CIC Studio s'installe à côté de BMW CIC Live Monitor et d'Android Auto (AAPlugin), et ne les remplace pas. Préparez Android Auto et CFW sur
**deux clés différentes** : les deux installateurs utilisent le même nom de fichier, `copie_scr.sh`.

## En cas de problème

| Problème | À vérifier |
|---|---|
| L'installation échoue ou rien n'apparaît dans les menus | Le rapport de la [clé de vérification](cle-verification.md), puis `REMOTE_HMI` |
| L'application se comporte mal après une mise à jour | Désinstallez-la, redémarrez le CIC, puis réinstallez-la ([les deux règles](#mettre-à-jour-désinstaller)) |
| L'application n'est pas proposée | Le chemin `plugins/cic-studio-s2/` à la racine, la clé en FAT32, CFW 0.12.0 ou plus récent. Le CIC peut aussi [mettre un moment à voir la clé](#5-installer-cic-studio) |
| L'import ne trouve pas le fichier | Le chemin exact `CFW_DATA/cic-studio-s2/screens.txt` |
| Un des trois écrans n'est pas importé | CIC Studio 0.9.20 ou plus récent, et les noms exacts `screens-default.txt`, `screens.txt` et `screens-2.txt` |
| Des tirets à la place des valeurs | Le moteur doit tourner ; la mesure n'existe peut-être pas sur ce calculateur |
| L'aiguille n'est pas fluide | Réglages > Fluidité, ou un thème plus léger (voir la jauge du thème) |
| Autre chose | Ouvrez une **Issue** avec le rapport de la [clé de vérification](cle-verification.md), sans VIN ni position GPS |
