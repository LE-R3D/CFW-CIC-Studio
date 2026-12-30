# Clé de vérification

[English](../en/check-stick.md) · [Retour à l'accueil](../../README.md)

Cette clé USB dit si **CFW** et **CIC Studio** peuvent s'installer dans votre voiture, **sans rien installer**.

> **Pas encore confirmée dans une voiture.** La version 1.0 n'a pas démarré dans la voiture d'essai : prenez la **1.1** ou plus récente. Celle-ci
> a passé des tests sur ordinateur, avec un CIC imité. Vous l'utilisez sous votre seule
> responsabilité : lisez l'[avertissement](avertissement.md).

## L'utiliser

1. Prenez une clé en **FAT32**, **vide**. Ne la mélangez pas avec la clé d'installation de CFW ou d'Android Auto : elles utilisent le même
   fichier `copie_scr.sh`.
2. Extrayez **tout** `CIC-Studio-verification-<version>.zip` à la racine : `copie_scr.sh`, `LISEZMOI.txt` et le dossier `VERIFICATION/`. Le
   ZIP est sur la page **Releases**, ou auprès de l'auteur tant que cette page est vide.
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
| Autoradio | Le programme d'affichage du CIC HIGH est là, et sa version est connue de CFW |
| Flash | Le dossier des plugins BMW existe, avec 64 Kio libres. CFW refuse de s'installer en dessous |
| Disque dur | 4 Mio libres pour CFW, CIC Studio et leur copie provisoire |
| Autres plugins | Il reste assez de numéros libres pour CFW |
| Affichage | Un vrai essai par-dessus l'écran BMW, en 1280 × 480 ou 800 × 480 |
| Déjà installé | Les versions de CFW et de CIC Studio, s'ils sont là |

Elle ne contrôle **pas** :

- **`REMOTE_HMI`** : vérifiez-le avec un logiciel de codage ([installation](installation.md)) ;
- **le moteur**, donc la liste des mesures disponibles. Voyez les [véhicules](vehicules.md).

## Pourquoi elle est sans danger pour vos réglages

- Elle lit le CIC et n'écrit que **sur la clé** et en **mémoire vive**, effacée au redémarrage. Elle ne touche ni à la flash, ni au disque
  dur, ni au codage, et ne parle à aucun calculateur.
- Le CIC ne redémarre qu'après la relecture du rapport, et **une seule fois par résultat** : une clé oubliée ne le fait pas redémarrer en boucle.
- Si l'essai d'affichage a bloqué le CIC, le contrôle suivant ne le refait pas.
- Le rapport ne contient ni VIN ni position GPS. Il donne les noms des plugins installés et la date du CIC.
