# Charge sur le CIC et optimisations

[English](../en/cic-load.md) · [Retour à l'accueil](../../README.md)

Un CIC est un appareil ancien, refroidi par un seul ventilateur. CIC Studio a donc été étudié, puis allégé, pour lui demander le moins de
travail possible. Cette étude porte sur la version **0.9.14**.

## L'essentiel

- **Page Sport du thème Carbone : 32 % de calcul en moins** qu'avant les optimisations, à la même fluidité. **53 % en moins** avec la limite
  à 30 images par seconde.
- **Cadrans standard sans thème : 83 % de calcul en moins**, et deux fois plus fluides.
- **Rien ne tourne pour rien** : page masquée, il n'y a plus de dessin ni de demande au moteur.
- **Aucune écriture** dans le CIC pendant l'affichage, sauf si vous activez le journal CSV.

> **Ce que ces chiffres ne disent pas.** Ils viennent d'un processeur **simulé**. Aucune température n'a été relevée dans une voiture. Moins de
> calcul va dans le bon sens pour le matériel, mais **rien ne permet de promettre qu'une usure est évitée**.

## Mesures de la version 0.9.14

Unité : millions d'instructions par seconde demandées au processeur. Plus le chiffre est petit, mieux c'est.

### Avant et après les optimisations

| Page, aiguilles en mouvement | 0.9.10, avant | 0.9.14 | 0.9.14, limite 30 images/s |
|---|---|---|---|
| Sport, thème Carbone | 88 | **60** (−32 %) | **41** (−53 %) |
| Cadrans standard, sans thème | 268 | **46** (−83 %) | **33** (−88 %) |
| Cadrans « Style CIC », sans thème | 67 | **110** (+64 %) | **79** (+18 %) |

La dernière ligne est une exception : ces anciens cadrans affichent maintenant 48 images par seconde au lieu de 24. Chaque image coûte un peu
moins, mais il y en a deux fois plus. **Préférez un thème**, ou activez la limite à 30 images par seconde.

Entre la 0.9.11 et la 0.9.14, la page Sport Carbone est passée de 56 à 60 : c'est le prix des aiguilles plus régulières.

### Page par page, avec les écrans fournis (M Sport bleu)

| Situation | Charge | Images/s |
|---|---|---|
| Sport : deux cadrans et barre de régime | 66 | 50 |
| Sport, limite à 30 images/s | 52 | 30 |
| Turbo : un cadran et un graphique | 29 | 49 |
| xDrive | 15 | 7 |
| Sport + : barre de régime et deux valeurs | 9 | 17 |
| FAP, Injecteurs : graphiques et valeurs | 6 | 1 |
| Sport, valeurs stables | 3 | 0 |
| Liste BMW | 3 | sans objet |
| Page masquée depuis plus de 20 s | presque 0 | 0 |

Ce qui coûte, ce sont les **grands cadrans en mouvement**. Quand rien ne change, rien n'est redessiné.

À titre de repère, Renesas annonce jusqu'à [1 080 millions d'instructions par seconde](https://design-reuse.com/news/12460/renesas-technology-600-mhz-superh-sh7785-performance-multimedia-systems.html)
pour ce type de processeur. Le débit réel est plus bas et n'est pas connu ici.

### Autres composants

| Composant | Ce que fait la 0.9.14 |
|---|---|
| Calculateur moteur, page à cadrans | 8 demandes de lecture par seconde |
| Calculateur moteur, page Sport avec barre de régime | 18 demandes par seconde, pour que la barre réagisse à temps |
| Calculateur moteur, page masquée | Aucune demande, sauf journal CSV en cours |
| Calculateur qui ne répond pas | Un essai toutes les 2 s pendant une minute, puis 5, 10 et enfin 30 s |
| Stockage, sans journal | Aucune écriture pendant l'affichage |
| Stockage, avec journal CSV | Une écriture toutes les 5 s, au lieu d'une par seconde |
| Mémoire des décors | Préparation d'avance limitée à 16 Mo |

## Ce qui a été optimisé

| Optimisation | Comment |
|---|---|
| **Compiler pour la vitesse** | Le même dessin demande moins d'instructions. L'application grossit de 35 Ko |
| **Garder le fond des cadrans** | Le décor est dessiné une fois ; seule l'aiguille est redessinée |
| **Ne redessiner que ce qui change** | Une valeur stable ne coûte presque rien |
| **Limiter les images** | Réglage « Fluidité » : maximale, ou environ 30 images par seconde |
| **Ralentir tout seul** | Si le dessin devient lent, l'application réduit le nombre d'images et simplifie le mouvement |
| **Lire seulement ce qui est visible** | Les autres mesures ne sont pas demandées |
| **S'arrêter quand la page est masquée** | Menu, caméra ou autre écran BMW : plus de dessin, puis fin de la lecture après 20 s |
| **Grouper les écritures du journal** | Cinq fois moins d'écritures |

Les optimisations de la 0.9.11 ont été contrôlées image par image : l'affichage est resté identique au pixel près.

## Réduire encore la charge

1. **CIC Studio > Réglages > Fluidité : 30 images/s.**
2. Choisissez un thème, surtout à la place des anciens cadrans « Style CIC ».
3. Pour les longs trajets, préférez une page sans grand cadran, comme **Sport +**.
4. Dans l'éditeur, surveillez la jauge de la fenêtre **Thème**.
5. N'activez le journal CSV que pour une session de mesure.

## Chaleur et usure : ce que l'on sait

- Un [seul ventilateur](https://www.manualslib.com/manual/1764038/Bmw-F01.html?page=62) refroidit tout l'appareil, disque dur compris.
- La chaleur et les grands écarts de température [font vieillir l'électronique](https://www.electronics-cooling.com/2026/01/rethinking-thermal-design-priorities-in-electronics-packaging/).
  Réduire le calcul est donc une précaution raisonnable.
- **Aucune source trouvée ne relie une panne de CIC à la charge d'une application.** L'âge et le disque dur sont aussi cités comme causes de
  panne, sans données à l'appui.

### Ce qu'il reste à mesurer dans une voiture

1. Activer **Logging** dans **Settings > CFW**, puis laisser la page Sport affichée 10 minutes, à l'arrêt et en extérieur. Les lignes `perf:`
   du journal donnent la fluidité et le temps de dessin réels.
2. Comparer la température du CIC après 20 minutes sur un écran BMW, puis après 20 minutes sur la page Sport, si l'outil de diagnostic la donne.

## Méthode

Le vrai fichier de l'application tourne dans un processeur SH4 simulé (QEMU 8.2), en 1280 × 480, avec un moteur simulé qui répond en 40 ms. Le
régime, le couple et la pression montent et descendent en continu : c'est un cas défavorable. Les instructions sont comptées pendant 8 secondes.
Deux séries de mesures sur la page Sport donnent le même résultat à 3 % près.

La copie de l'image vers l'écran, faite par CFW, n'est pas comptée. Le reste de l'activité du CIC non plus.

Pour refaire les mesures : [`outils/banc/charge/`](../../outils/banc/charge).

---

L'installation et l'utilisation se font sous votre seule responsabilité : lisez l'[avertissement](avertissement.md).
