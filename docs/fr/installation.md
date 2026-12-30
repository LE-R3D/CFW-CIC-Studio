# Installation

[English](../en/installation.md) · [Retour à l'accueil](../../README.md)

L'installation se fait en trois temps : préparer la voiture, installer **CFW** (la base qui permet d'ajouter des applications), puis installer
**CIC Studio**. L'éditeur, lui, ne s'installe pas : c'est une page web.

> **Avant de commencer.** Vous modifiez le logiciel d'un autoradio, sous votre seule responsabilité : lisez l'[avertissement](avertissement.md). Restez à l'arrêt, branchez une alimentation stable sur la
> batterie, et ne coupez pas le contact et ne retirez pas la clé pendant l'opération.

## 1. Ce qu'il faut

| Élément | Où le trouver |
|---|---|
| Un CIC HIGH compatible | [Vérifier sa voiture](vehicules.md) |
| `REMOTE_HMI` actif | À coder une fois, voir l'étape 2 |
| Une clé USB en **FAT32** | |
| `CFW-0.12.0-usb.zip` | [CFW de josemalm32](https://github.com/josemalm32/cic-plugin-framework) |
| `CIC-Studio-<version>.zip` | Page **Releases** de ce dépôt, ou l'auteur tant que cette page est vide |
| `CIC-Studio-<version>.html` | Même endroit. C'est l'éditeur, pour l'ordinateur |

## 2. Activer `REMOTE_HMI`

Avec votre logiciel de codage BMW habituel, dans le CIC, réglez `REMOTE_HMI` sur `aktiv`. C'est l'étape la plus technique : si vous
n'avez jamais codé de voiture, faites-vous aider. CIC Studio ne fait pas ce codage lui-même.

## 3. Installer CFW

Passez à l'étape 4 si **Settings > CFW** existe déjà dans la voiture.

1. Extrayez **tout** le contenu de `CFW-0.12.0-usb.zip` à la racine de la clé. Vous devez voir `copie_scr.sh`, `CFW/` et `plugins/`.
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

## 4. Installer CIC Studio

1. Extrayez `CIC-Studio-<version>.zip` à la racine de la clé. Vous devez voir **`plugins/cic-studio-s2/`**, et non un dossier dans un autre.
   Sous Windows, si l'extraction est refusée : clic droit sur le ZIP, **Propriétés**, cochez **Débloquer**, puis **OK**.
2. Insérez la clé, voiture à l'arrêt et CIC démarré.
3. Ouvrez **Settings > CFW**, puis l'installation et la gestion des applications, et choisissez **CIC Studio**.
4. Ouvrez **Vehicle Information > CIC Studio**. La première ligne du menu montre la version et le code des écrans utilisés.

Au premier lancement, l'écran fourni est affiché. Vous pouvez changer de configuration dans **Réglages**, ou importer la vôtre.

## 5. Importer vos écrans

1. Dans l'éditeur, faites **Exporter USB** ([guide complet](editeur.md#exporter-vers-la-voiture)). Choisissez **CIC Studio**. Le fichier doit être ici :
   `CFW_DATA/cic-studio-s2/screens.txt`.
2. Dans la voiture : **CIC Studio > Réglages > Importer les écrans depuis l'USB**.
3. Comparez le code de huit caractères affiché dans la voiture avec celui de l'éditeur. S'il est identique, c'est le bon fichier.

Un fichier qui contient une erreur ne change rien : la voiture indique la ligne et la raison.

## 6. Régler l'application

Dans **CIC Studio > Réglages** :

| Réglage | Effet |
|---|---|
| Configuration | Passer des configurations fournies à la vôtre, sans rien effacer |
| Puissance | CV ou kW |
| Affichage | Pages d'origine en cadrans, numérique, barres ou minimal |
| Mode nuit | Assombrir les écrans |
| Fluidité | Maximale, ou 30 images par seconde pour ménager le CIC |
| Alerte régime | Avance de la barre clignotante, de 0 à 0,8 s |
| Alerte eau, huile, turbo | Vos seuils personnels |
| Journal CSV | Enregistrer une session, puis l'exporter sur la clé pour les Chronos |
| Effacer les maximums de session | Efface les valeurs maximales mémorisées par l'application |
| Écrans d'origine | Retire votre fichier importé |

L'application est en français, en espagnol, ou en anglais pour toutes les autres langues du CIC.

## Mettre à jour, désinstaller

- **Mettre à jour** : refaites l'étape 4 avec le nouveau ZIP. Vos écrans importés sont gardés.
- **Retirer CIC Studio** : dans la gestion des applications de CFW, **Options > Remove**.
- **Retirer CFW** : utilisez `CFW-Uninstaller-<version>.zip`, fourni par josemalm32.

CIC Studio s'installe à côté de BMW CIC Live Monitor et d'Android Auto (AAPlugin), et ne les remplace pas. Préparez Android Auto et CFW sur
**deux clés différentes** : les deux installateurs utilisent le même nom de fichier, `copie_scr.sh`.

## En cas de problème

| Problème | À vérifier |
|---|---|
| L'application n'est pas proposée | Le chemin `plugins/cic-studio-s2/` à la racine, la clé en FAT32, CFW 0.12.0 |
| L'import ne trouve pas le fichier | Le chemin exact `CFW_DATA/cic-studio-s2/screens.txt` |
| Des tirets à la place des valeurs | Le moteur doit tourner ; la mesure n'existe peut-être pas sur ce calculateur |
| L'aiguille n'est pas fluide | Réglages > Fluidité, ou un thème plus léger (voir la jauge du thème) |
| Autre chose | Ouvrez une **Issue**, sans VIN ni position GPS |
