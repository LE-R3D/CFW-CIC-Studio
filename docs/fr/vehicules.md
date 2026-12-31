# Véhicules testés et compatibles

[English](../en/vehicles.md) · [Retour à l'accueil](../../README.md)

## En bref

- **Une seule voiture a servi aux essais** : une BMW 535d xDrive Touring (F11) de 2012.
- **Les autres BMW séries E et F équipées du CIC HIGH devraient fonctionner**, mais personne ne l'a encore vérifié avec CIC Studio.
- Le type d'autoradio compte plus que le modèle : il faut un **CIC HIGH**, pas un CIC MID ni un NBT.

## La voiture testée

| | |
|---|---|
| Modèle | BMW Série 5 Touring 535d xDrive, F11, 2012 |
| Moteur | N57, 6 cylindres diesel, calculateur reconnu `D73N57E0` |
| Autoradio | CIC HIGH « Navigation Professional » (option 609), Harman/Becker, référence BMW 65 12 9 289 247 |
| Logiciel | CFW 0.12.5 de josemalm32, installé par-dessus la 0.12.0 |

### Ce qui a été vu dans cette voiture

| Fonction | Résultat |
|---|---|
| Écrans, cadrans, menus et réglages en français | Fonctionnent |
| Régime, puissance, couple, pression turbo, huile, eau | Valeurs en direct |
| Filtre à particules : suies, cendres, pression, température, distance, régénération en cours | Valeurs en direct |
| Air et injection : pression et consigne d'admission, débit d'air, pression de rail et consigne, quantité injectée | Valeurs en direct |
| Corrections des cylindres 1 à 6 | Valeurs en direct |
| Import d'écrans faits dans l'éditeur | Fonctionne |
| Taille des courbes réglée dans l'éditeur (0.9.16) | Fonctionne |
| Les trois écrans Par défaut, Écran 1 et Écran 2 (0.9.20) | S'affichent bien |
| [CFW-CIC-USB-CHECK](cle-verification.md) 1.2 | Répond « compatible », puis redémarre le CIC |

La voiture a roulé avec plusieurs versions, jusqu'à la 0.9.18, et la 0.9.20 y a été installée. Le 31 décembre 2026, CFW 0.12.5 et la version d'essai 0.9.21 s'y sont installés sans problème, moteur tournant. La barre de régime qui prévient avant la zone rouge, l'état du DSC et le retour rapide depuis le
multimédia et la navigation y sont confirmés, ainsi que le choix de la langue (0.9.18).

**Retour depuis une autre application, d'après le journal de la 0.9.17 :** la première image arrive 4,4 à 5,2 s après la demande. Le CFW en prend 1,1 à 1,8 pour
ouvrir l'écran. Sur 8 retours, caméras comprises, les valeurs étaient dans la première image 5 fois, et 0,4 s plus tard les 3 autres fois. La 0.9.17 fait gagner une demi-seconde
au mieux, pas à chaque retour.

### Ce qui n'est pas disponible sur cette voiture

- Le couple réel sur l'essieu avant : la voiture ne répond pas à cette demande.
- Le niveau d'huile et la pression des pneus : le module ne sait pas les lire, sur aucun modèle.
- Le lambda, avec la 0.9.22. La lecture ajoutée ensuite n'a pas encore été essayée en voiture.
- L'avance à l'allumage, le papillon, la wastegate et la basse pression de carburant : le profil de ce diesel ne les fournit pas.

## Les autres voitures

> **Compatibilité probable, pas prouvée.** Elle vient des 85 profils de lecture de BMW CIC Live Monitor 0.9.1, qui reconnaissent
> 182 identifiants de calculateurs. Aucun essai de CIC Studio n'a été fait sur ces modèles.

> **Avant toute installation**, passez la [clé de vérification CFW-CIC-USB-CHECK](cle-verification.md) : elle contrôle le CIC, la place libre et l'affichage sans rien
> installer. Les points ci-dessous la complètent, ou aident avant d'acheter une voiture ou un CIC.

### 1. Vérifier l'autoradio

Il faut réunir ces trois points :

1. un **CIC HIGH**. Sur une voiture d'origine, c'est la « Navigation Professional », option **609** dans un décodeur de VIN. L'option 609
   existe aussi avec le NBT, qui n'est pas compatible : regardez aussi la date de production ;
2. **`REMOTE_HMI` actif** (voir l'[installation](installation.md)) ;
3. **[CFW 0.12.5](https://github.com/josemalm32/cic-plugin-framework/releases/download/v0.12.5/CFW-0.12.5-usb.zip)**. Vérifiez aussi vous-même la version de `HmiMain`, le programme d'affichage du CIC : de B0909 à B1008 (2009-2010), il faut CFW 0.12.3 ou plus récent ; la 0.12.5 convient. CIC Studio marche aussi avec CFW 0.12.0.

Périodes où BMW montait le CIC, d'après [BimmerTech](https://www.bimmer-tech.net/blog/item/54-bmw-cic-nbt-nbtevo). Ces dates sont
indicatives et changent selon le pays :

| Série | Châssis | CIC monté environ de… à… |
|---|---|---|
| 1 | E81, E82, E87, E88 | 09/2008 à 03/2014 |
| 1 | F20, F21 | 09/2011 à 03/2013 |
| 3 | E90, E91, E92, E93 | 09/2008 à 10/2013 |
| 3 | F30, F31 | 02/2012 à 11/2012 |
| 5 | E60, E61 | 11/2008 à 05/2010 |
| 5 | F07 | 10/2009 à 07/2012 |
| 5 | F10, F11 | 2010 à 09/2012 |
| 6 | E63, E64 | 11/2008 à 07/2010 |
| 6 | F06, F12, F13 | 12/2010 à 03/2013 |
| 7 | F01, F02, F03, F04 | 11/2008 à 07/2013 (F04 : 06/2015) |
| X1 | E84 | 10/2009 à 06/2015 |
| X3 | F25 | 10/2010 à 04/2013 |
| X5, X6 | E70, E71 | 10/2009 à 06/2013 (E71 : 08/2014) |
| Z4 | E89 | à partir de 04/2009 |

Une voiture plus ancienne peut convenir si un CIC HIGH y a été installé après coup.

### 2. Vérifier le moteur

| Moteur | Exemples de modèles |
|---|---|
| **Diesel** N47 | 118d, 120d, 318d, 320d, 520d, X1, X3 |
| **Diesel** N57 | 325d, 330d, 530d, 535d, 730d, X5, X6 |
| **Diesel** M57 | 325d, 330d, 335d, 530d, 535d, X3, X5 |
| **Diesel** M47 | 118d, 120d, 318d, 320d, 520d, X3 |
| **Diesel** M67 | 740d, 745d |
| **Essence** N45, N46 | 116i, 118i, 318i, 320i |
| **Essence** N43 | 118i, 318i, 320i, 520i |
| **Essence** N13, N20 | 116i, 320i, 328i, 528i, X1, X3 |
| **Essence** N51, N52 | 325i, 330i, 525i, 530i, Z4 |
| **Essence** N53, N54 | 135i, 325i, 330i, 335i, 535i |
| **Essence** N55 | 135i, 335i, 535i, X3, X5 |
| **Essence** M54 | 525i, 530i, 730i |
| **Essence** N62, N63 | 540i, 545i, 550i, 650i, 750i, X5, X6 |
| **Essence** N73, N74 | 760i |
| **Essence** S54, S55, S63, S65, S85 | M3, M4, M5, M6, Z4 M |

Ces modèles sont des exemples de l'éditeur : certains n'ont jamais reçu de CIC HIGH d'origine. La voiture identifie elle-même son
calculateur ; si elle ne le reconnaît pas, le module n'affiche aucune valeur inventée.

### 3. Ce qui peut changer d'une voiture à l'autre

- **Le nombre de mesures.** Un N57 en propose jusqu'à 28 avec la 0.9.22, et 30 avec la batterie et le lambda (expérimental, pas encore essayé en voiture). Une valeur absente s'affiche avec des tirets.
- **Le volet xDrive** : séries F avec l'ICM et la boîte de transfert reconnus, essayé dans la F11. Depuis la 0.9.22, aussi les boîtes de transfert des E90,
  E91 et E92, des X5 et X6 E70 et E71, et du X1 E84 : couple avant, consigne et état de l'embrayage. Cette lecture des séries E n'a été essayée dans aucune
  voiture. Une E60 ou E61 n'est pas dans la liste.
- **L'écran** : 1280 × 480 ou 800 × 480, les deux sont pris en charge. Le dessin de la voiture du volet xDrive n'apparaît qu'en 1280 × 480.

## Vous avez essayé sur une autre voiture ?

Ouvrez une **Issue** avec le modèle, l'année, le moteur, la version du CFW, le rapport de la [clé de vérification](cle-verification.md) et ce qui marche ou non. C'est ainsi que la liste des voitures
testées grandira. Retirez le VIN des photos et la position GPS des journaux.
