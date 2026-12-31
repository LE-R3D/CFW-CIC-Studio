# CFW-CIC-USB-CHECK, la clé de vérification

[English](../en/check-stick.md) · [Retour à l'accueil](../../README.md)

**CFW-CIC-USB-CHECK** est une clé USB qui dit si **CFW** et **CIC Studio** peuvent s'installer dans votre voiture, **sans rien installer**.

> **Essayée dans une seule voiture**, une 535d F11 où CFW fonctionnait déjà. La version **1.2** y a tout contrôlé, a répondu « compatible » et a
> redémarré le CIC. Prenez-la, ou une plus récente : la 1.0 ne démarrait pas, et la 1.1 disait à tort « incompatible ». La clé s'utilise sous votre
> seule responsabilité : lisez l'[avertissement](avertissement.md).

## L'utiliser

1. Prenez une clé en **FAT32**, **vide**. Ne la mélangez pas avec la clé d'installation de CFW ou d'Android Auto : elles utilisent le même
   fichier `copie_scr.sh`.
2. Extrayez **tout** `CFW-CIC-USB-CHECK-<version>.zip` à la racine : `copie_scr.sh`, `LISEZMOI.txt` et le dossier `VERIFICATION/`. Le
   ZIP est sur la page [Releases](https://github.com/LE-R3D/CFW-CIC-Studio/releases).
3. Voiture à l'arrêt, contact mis, CIC complètement démarré et sur un menu BMW : insérez la clé.
4. Un écran « CIC PLUGIN FRAMEWORK » s'affiche. C'est l'essai d'affichage : CFW ne s'installe pas.
5. **Le CIC redémarre tout seul.** Ce redémarrage signifie que le rapport a été écrit sur la clé, puis relu sans erreur. Attendez la fin du
   redémarrage et retirez la clé.
6. Ouvrez `RAPPORT-001.TXT` sur un ordinateur. Il est en français puis en anglais, et finit par la ligne `FIN DU RAPPORT`.

### Si le CIC ne redémarre pas

| À l'écran | Signification |
|---|---|
| `DEJA FAIT` | Ce résultat est déjà sur la clé. Pour recommencer, effacez le fichier `RAPPORT-001.TXT` |
| `RAPPORT NON ECRIT` | La clé est pleine, protégée ou abîmée : prenez-en une autre |
| `20 RAPPORTS, VIDER LA CLE` | Effacez les anciens rapports |
| Rien, mais `VERIFICATION/JOURNAL.TXT` est sur la clé | Le CIC a lu la clé, puis s'est arrêté. Joignez `JOURNAL.TXT` et `EN-COURS.TXT` à votre message |
| Rien, et pas de `JOURNAL.TXT` | Le CIC n'a pas lancé la clé : `copie_scr.sh` doit être à la racine et non dans un dossier, la clé en FAT32, et insérée une fois le CIC démarré |

Sans rapport, il n'y a **pas de conclusion**, ni bonne ni mauvaise.

## Lire le résultat

| Résultat | Signification |
|---|---|
| **COMPATIBLE** | Toutes les conditions contrôlées sont réunies. Ce n'est pas une garantie |
| **A CONFIRMER** | Rien ne s'y oppose, mais un point n'a pas pu être vérifié. Le rapport dit lequel |
| **INCOMPATIBLE EN L'ETAT** | Une condition manque. Le rapport dit laquelle, et quoi faire quand il y a une solution |

## Ce qu'elle contrôle

| Point | Condition |
|---|---|
| Menus BMW et flash | Le dossier des plugins BMW existe, avec 64 Kio libres. CFW refuse de s'installer en dessous |
| Disque dur | 4 Mio libres pour CFW, CIC Studio et leur copie provisoire |
| Autres plugins | Il reste assez de numéros libres pour CFW |
| Affichage | Un vrai essai par-dessus l'écran BMW, en 1280 × 480 ou 800 × 480 |
| Déjà installé | Les versions de CFW et de CIC Studio, s'ils sont là |

## Ce que vous devez vérifier vous-même

La clé ne contrôle **pas** ces trois points, et le rapport le rappelle :

- **`REMOTE_HMI`** : vérifiez-le avec un logiciel de codage ([installation](installation.md)) ;
- **`HmiMain`**, le programme d'affichage du CIC : c'est à vous de vérifier sa version. Sur un CIC de 2009-2010 (versions B0909 à B1008), prenez
  CFW 0.12.3 ou plus récent ([`CFW-0.12.5-usb.zip`](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip)), sinon les applications peuvent manquer dans les menus ;
- **le moteur**, donc la liste des mesures disponibles. Voyez les [véhicules](vehicules.md).

## Pourquoi elle est sans danger pour vos réglages

- Elle lit le CIC et n'écrit que **sur la clé** et en **mémoire vive**, effacée au redémarrage. Elle ne touche ni à la flash, ni au disque
  dur, ni au codage, et ne parle à aucun calculateur.
- Le CIC ne redémarre qu'après la relecture du rapport, et **une seule fois par résultat** : une clé oubliée ne le fait pas redémarrer en boucle.
- Si l'essai d'affichage a bloqué le CIC, le contrôle suivant ne le refait pas.
- Le rapport ne contient ni VIN ni position GPS. Il donne les noms des plugins installés et la date du CIC.
