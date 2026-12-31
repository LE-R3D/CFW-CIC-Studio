# Guide de l'éditeur CIC Studio HTML

[English](../en/editor.md) · [Retour à l'accueil](../../README.md)

CIC Studio HTML est l'atelier où vous dessinez vos écrans. C'est **un seul fichier** à ouvrir dans un navigateur récent, de préférence sur
ordinateur. Rien à installer, rien n'est envoyé sur Internet, et il marche hors ligne.

L'aperçu est dessiné par **le même code que celui de la voiture**. Les valeurs, elles, sont simulées.

![L'éditeur](../images/editeur.png)

**Sommaire** : [Premier écran](#votre-premier-écran-en-cinq-minutes) · [La fenêtre](#la-fenêtre) · [Les trois écrans](#les-trois-écrans) · [Moteur](#choisir-son-moteur) ·
[Pages](#pages-et-modèles) · [Éléments](#éléments-et-mesures) · [Design](#design--régler-un-élément) ·
[Thème](#thème--habiller-toutes-les-pages) · [Motricité](#motricité--le-volet-xdrive) · [Logo](#logo) · [Cockpit](#cockpit-et-duo-sport) ·
[Listes](#listes-bmw) · [Alertes](#alertes) · [Exporter](#exporter-vers-la-voiture) · [Chronos](#chronos--mesurer-ses-accélérations) ·
[Limites](#limites-à-connaître)

## Votre premier écran en cinq minutes

1. Ouvrez `CIC-Studio-<version>.html`.
2. En haut à gauche, cliquez sur le moteur et choisissez le vôtre, puis **Nouveau projet**.
3. Cliquez sur **Modèles** et prenez un projet complet, par exemple **Horizon**.
4. Cliquez sur un élément de l'aperçu : déplacez-le, agrandissez-le, ou double-cliquez pour changer ses couleurs.
5. Cliquez sur **Exporter USB**, choisissez **CIC Studio**, puis **Écrire sur la clé**.
6. Dans la voiture, à l'arrêt : **CIC Studio > Réglages > Importer les écrans depuis l'USB**.

CIC Studio n'est pas encore dans la voiture ? Passez d'abord la [clé de vérification CFW-CIC-USB-CHECK](cle-verification.md), puis suivez l'[installation](installation.md).

## La fenêtre

| Zone | Contenu |
|---|---|
| En haut | **Éditeur** ou **Chronos**, **Aide**, **Importer** un projet, **Exporter USB** |
| Deuxième ligne | Moteur, **Par défaut**, **Écran 1** ou **Écran 2**, puis **Pages**, **Listes BMW**, **Alertes**, annuler, rétablir, **Code** |
| À gauche | Les mesures à ajouter, et les éléments **Courbe**, **Régime** et **Texte** |
| Au centre | L'aperçu, le choix du rendu, les boutons de style et la bande des pages |
| À droite | Les **Propriétés** de la page ou de l'élément choisi |

Au-dessus de l'aperçu, vous choisissez la taille de l'écran (**1280 × 480** ou **800 × 480**), la grille, l'animation des valeurs et le plein
écran.

Sous l'aperçu, trois rendus :

- **0.9.1** : ce que montrerait BMW CIC Live Monitor, sans style ;
- **Sans thème** : CIC Studio, avec un style par élément ;
- **Avec thème** : le rendu complet, celui à utiliser normalement.

Raccourcis : **Ctrl + Z** annule, **Ctrl + Y** rétablit. Le champ de recherche au-dessus des mesures trouve une mesure par son nom.

**Aide** contient un rappel de l'utilisation, les licences et le bouton **Version hors ligne**, qui enregistre l'éditeur en un seul fichier à garder
ou à transmettre.

Le projet est enregistré tout seul dans le navigateur. Vider les données du navigateur l'efface : gardez une copie avec **Exporter USB**.

## Les trois écrans

L'application garde **trois écrans complets**, chacun avec ses pages, ses listes BMW et son thème : par exemple un pour la route et un pour le
circuit. L'éditeur les prépare tous les trois, sans changer de projet. Il faut **CIC Studio 0.9.20** ou plus récent dans la voiture.

![Le choix entre les trois écrans](../images/studio-trois-ecrans.png)

| Écran, dans l'éditeur et dans la voiture | Fichier | Fourni avec l'application |
|---|---|---|
| **Par défaut** | `screens-default.txt` | M Sport bleu |
| **Écran 1** | `screens.txt` | M Sport bleu, à remplacer par le vôtre |
| **Écran 2** | `screens-2.txt` | M Sport ambre |

1. Choisissez l'écran en haut de l'éditeur. Tout ce que vous modifiez concerne l'écran affiché.
2. Faites un seul **Exporter USB** : les trois fichiers partent ensemble, dans `CFW_DATA/cic-studio-s2/`.
3. Dans la voiture, importez une fois, puis choisissez l'écran dans **Réglages > Configuration**.

- **Annuler** et **Rétablir** agissent sur l'écran affiché.
- Les **alertes** sont communes aux trois écrans : ce sont des seuils de la voiture.
- **Modèles** copie un écran dans un autre, ou rétablit celui fourni avec l'application.
- Un projet fait avec une version précédente reste dans l'écran 1, et dans l'écran 2 s'il en avait un.

## Choisir son moteur

Cliquez sur le moteur en haut à gauche, puis choisissez le carburant, la famille (N47, N57, N55…) et, si vous le connaissez, le calculateur.

- **Nouveau projet** crée des pages adaptées à ce moteur.
- **Appliquer le profil** garde vos pages et change seulement la liste des mesures.

Ce choix sert à l'éditeur. Dans la voiture, l'application reconnaît elle-même le calculateur.

## Pages et modèles

Un projet contient **1 à 8 pages**. Dans la voiture, on passe de l'une à l'autre avec la molette iDrive. La bande du bas permet de les
ajouter et de les choisir ; à droite, **Avant** et **Après** changent leur ordre, **Dupliquer** en crée une copie, et vous pouvez les renommer.

![Les modèles de pages](../images/studio-modeles.png)

| Modèles | Contenu |
|---|---|
| Projets complets | Vos autres écrans, à copier, puis M Sport bleu, M Sport ambre, Carbone, Horizon, Nuit : six pages prêtes à l'emploi |
| Duo Sport | Une page avec deux grands cadrans, puissance et couple |
| BMW 535d xDrive | Sport, FAP, Turbo, Injecteurs |
| Adaptés au profil | Pages faites pour le moteur choisi : Sport, Quotidien, Valeurs, FAP, Turbo, Courbes, Injecteurs |
| Live Monitor | Les pages intégrées du projet d'origine : Conduite, Moteur, FAP, Courbes |
| Page vide | Pour partir de zéro |

**Rétablir M Sport bleu, d'origine** (M Sport ambre pour l'écran 2) et **Rétablir les 4 pages 535d** remettent des pages de départ. Un projet complet remplace le vôtre ; les autres modèles s'ajoutent après la page en cours. **Annuler** revient en arrière.

## Éléments et mesures

Cliquez sur une mesure, ou glissez-la sur l'aperçu. Un N57 en propose 28 :

- **Principales** : régime, pression turbo, puissance, couple, accélérateur ;
- **Températures** : eau, huile, air admis, gaz d'échappement ;
- **Air et turbo** : pression d'admission, consigne, pression atmosphérique, débit d'air ;
- **Injection** : pression de rail, consigne, quantité injectée ;
- **Filtre à particules** : suies, cendres, régénération, distance, température, pression différentielle ;
- **Cylindres** : corrections 1 à 6.

Les moteurs essence ont leurs propres mesures, par exemple l'avance à l'allumage ou le papillon, si leur calculateur les fournit.
**Expérimental, après la 0.9.22, pas encore essayé en voiture :** la tension de batterie existe pour presque tous les moteurs, et le lambda avant le filtre à particules pour 26 calculateurs diesel. Un fichier qui contient la batterie est refusé en entier par la version 0.9.22 et les précédentes.

Chaque mesure peut s'afficher de plusieurs façons :

| Affichage | Usage |
|---|---|
| **Cadran** | Aiguille et graduation |
| **Valeur** | Le nombre seul |
| **Barre** | Remplissage horizontal |
| **Courbe** | Évolution dans le temps, jusqu'à 3 mesures ensemble |
| **Régime** | Barre de régime qui clignote près de la zone rouge |
| **Texte** | Un titre libre |

Une page accepte **une seule courbe** et **une seule barre de régime**, et au plus deux cadrans. Les éléments ne peuvent pas se chevaucher.

Pour placer un élément, faites-le glisser ; tirez ses coins pour le redimensionner. **Position et dimensions** donne les chiffres exacts, sur une grille de 12 colonnes et 6 lignes. **Dupliquer** et **Supprimer** sont en bas.

Dans **Propriétés** :

- **Nom affiché** : votre propre nom, en français, anglais, allemand, russe, arabe, chinois, japonais… ([comment ça marche](polices.md)). Laissez vide pour le nom habituel,
  traduit par la voiture. **Utiliser ce nom partout** l'applique à toutes les pages et à toutes les listes.
- **Nom en décélération** : pour la puissance et le couple, le nom montré quand vous levez le pied.
- **Affichage** : transforme l'élément en cadran, valeur, barre ou courbe sans le recréer.
- **Échelle personnalisée** : minimum et maximum.
- **Zones de couleur** : début de la zone haute et de la zone rouge. Pour le régime, c'est la zone où la barre clignote.
- **Courbe** : jusqu'à trois mesures (**Série 1, 2, 3**), chacune avec son nom ; **Graduations et échelles réglables** ; durée de 30 secondes, 1, 2, 3
  ou 5 minutes ; chiffres affichés ou non, et leur taille ; une échelle par mesure : **Automatique** (suit les valeurs), **Complète** ou
  **Personnalisée**.
- **Hauteur des courbes** et **Épaisseur du trait** (0.9.16) : agrandissent les courbes à l'intérieur de leur graphique, de 30 à 95 % de sa hauteur et
  de 1 à 8 pixels, sans toucher au reste de la page. L'échelle se resserre alors autour des valeurs ; une mesure à échelle personnalisée garde la
  sienne. **Taille d'origine** annule.

## Design : régler un élément

**Double-cliquez** sur un élément, ou utilisez le bouton **Design**.

![La fenêtre Design](../images/studio-design.png)

| Onglet | Réglages |
|---|---|
| **Couleurs** | Début, milieu et fin de l'échelle, reflets et repères, valeur, nom et unité |
| **Cadran** ou **Barre** | Huit formes : Style habituel, Blocs, Ruban, Double filet, Traits fins, Perles, Croissant, Inclinés ; largeur, lunette, lueur, chiffres |
| **Aiguille** | Pointe large avec ombre, ou trait fin |
| **Texte** | Nom, et taille de la valeur, du nom et de l'unité, chacune de 40 à 250 % |
| **Cadre** | Sans cadre, contour fin ou fond teinté |

Le curseur **Niveau simulé** fait monter et descendre la valeur pour juger le résultat.

Avec **Appliquer à**, choisissez la portée : cet élément, le même type sur la page, ou le même type dans tout le projet.

Palettes toutes prêtes : Braise, Glacier, Rubis, Émeraude, Violet, Platine, Motorsport. **Comme le thème** annule un réglage particulier ;
**Modifier le thème** ouvre les réglages communs.

### Design sans thème

Avec le rendu **Sans thème**, Design propose d'autres réglages, plus détaillés. Ils sont gardés à part de ceux du thème.

| Onglet | Réglages |
|---|---|
| **Styles** (en haut) | Sport CIC, Sport Plus, Classique, Alpin, Piste, Épure |
| **Cadran** | Huit formes : Segments biseautés, Ruban, Traits classiques, Barrettes, Double arc, Perles, Croissant, Inclinés ; ouverture de 180 à 270° ; épaisseur ; 3 à 8 divisions et 2 à 5 sous-divisions ; base ouverte, pleine ou métallisée ; cerclage ; éclairage fixe ou progressif |
| **Couleurs** | Uniforme, dégradé ou trois zones, avec point médian ; couleur des graduations, de la valeur, du libellé et du fond |
| **Aiguille** | Pointe extérieure, fuselée, droite ou index court ; couleur, largeur, portée |
| **Texte** | Chiffres Montserrat, Étroit ou Segments ; tailles ; chiffres de l'échelle masqués, compacts ou agrandis ; centre avec l'unité, la valeur ou les deux ; libellé masqué, standard ou en capitales |
| **Cadre** | Sans cadre, droit, arrondi, liseré haut ou liseré gauche |

- **Mémoriser** garde ce style dans le navigateur, un par type d'élément. **Rappeler** le réapplique, même dans un autre projet.
- **Style d'origine** retire tous ces réglages.

Avec le rendu **0.9.1**, Design ne propose que la couleur (huit prêtes ou la vôtre) et l'échelle : c'est tout ce que Live Monitor sait afficher.

## Thème : habiller toutes les pages

Un thème change l'ensemble du projet d'un coup. Trois bases : **Carbone** (orange), **Horizon** (bleu) et **Nuit** (sombre).

![La fenêtre Thème](../images/studio-theme.png)

| Onglet | Réglages |
|---|---|
| **Couleurs** | Sept palettes, ou vos couleurs : échelle, titres et onglet actif, reflets et repères |
| **Fond** | Anthracite, Bleu nuit, Noir, Brun, Vert sombre, Bordeaux, ou vos deux couleurs ; dégradé lisse ou carbone tissé |
| **Cadrans** | Lunette, largeur de l'anneau, lueur, aiguille |
| **Nuit** | Le thème du mode nuit : **Ambre automatique**, ou **Personnalisé** avec sa teinte, son anneau et sa lueur. Il s'active ensuite dans la voiture |
| **Motricité** | Le dessin du volet xDrive |
| **Récupération** | L'affichage de la puissance et du couple en décélération, voir ci-dessous |
| **Partage** | **Télécharger** le thème seul, **Ouvrir un fichier** reçu, ou coller un code et **Utiliser le code** |

Un élément réglé dans **Design** garde ses propres couleurs quand le thème change. **Tout remettre comme le thème** les efface.

La liste en haut à gauche choisit la page montrée, et le bouton **Nuit** à côté affiche l'aperçu de nuit.

**Récupération** propose quatre façons de montrer une valeur négative, quand vous levez le pied :

| Choix | Effet |
|---|---|
| **Zone** | Une zone de récupération se remplit avant le zéro |
| **Cadran entier** | L'arc repart de zéro dans une autre couleur |
| **Signe moins** | La valeur devient négative, l'aiguille reste à zéro |
| **Zéro** | Rien ne passe sous zéro |

Avec les deux premiers, le nom devient « Frein moteur » pour le couple et « Récupération » pour la puissance. La couleur peut être bleue, verte,
celle du thème ou blanche. **Décélération simulée** permet de voir le résultat.

La jauge en bas estime le travail demandé au CIC. Si elle est élevée, la page peut être moins fluide : réduisez le nombre de grands cadrans.

## Motricité : le volet xDrive

![Le réglage du dessin xDrive](../images/studio-motricite.png)

Choisissez la transmission (**xDrive**, **sDrive** ou sans dessin), le moteur dessiné (**L4**, **L6** ou **V8**), la teinte du métal (sept prêtes ou la vôtre), et si la
**Consigne AV** est affichée. La consigne est le couple demandé à l'essieu avant, pas un couple mesuré.

![Un volet xDrive dans l'éditeur](../images/studio-xdrive.png)

Ce volet montre aussi l'état du DSC et la protection de la boîte de transfert, sur les séries F reconnues.

## Logo

![La fenêtre Logo](../images/studio-logo.png)

Les emblèmes fournis sont des **dessins originaux du projet**. Ils montrent ce qu'on peut faire. Pour mettre le vôtre :

1. Cliquez sur **Logo**, puis **Importer une image**. Une image simple et contrastée donne le meilleur résultat.
2. Choisissez **Retirer le blanc** pour un fond transparent, ou **Monochrome** pour une seule couleur.
3. Ajustez les couleurs, quatre au maximum. Blanc, Ambre, Bleu, Vert et Rouge les changent d'un coup ; **Origine** revient à l'image.
4. Choisissez l'**Emplacement** : remplacer ce logo, l'ajouter sur cette page, ou créer une page Sport avec le logo. Réglez la **Taille du motif**.
5. **Texte sur 0.9.1** est le mot affiché à la place du logo dans Live Monitor, qui ne sait pas dessiner d'image.
6. Cliquez sur **Appliquer le logo**.

L'image est convertie sur votre ordinateur et n'est pas envoyée. Si vous partagez votre configuration, vérifiez que vous avez le droit de
partager ce logo.

## Cockpit et Duo Sport

**Cockpit** crée des pages qui gardent deux cadrans en place pendant que le centre change. Six styles et huit volets :

| Volet | Contenu |
|---|---|
| Sport | Puissance, couple, températures, régime |
| xDrive | Séries F : état du DSC et boîte de transfert. Séries E : couple avant, consigne et embrayage |
| Therm. | Huile, eau, admission, entrée du filtre à particules |
| Turbo | Pressions, consigne, débit d'air |
| FAP | Régénération, suies, pression, distance |
| Inj. | Pression de rail et corrections des cylindres |
| Chronos | Derniers temps mesurés, si la vitesse est disponible |
| Accès | Raccourcis entre les volets, et retour au menu |

Cliquez sur un volet pour l'ajouter après la page en cours, ou sur **Créer les huit pages** pour remplir tout le projet.

**Duo Sport** ajoute une page avec deux grands cadrans, puissance et couple. Le bouton apparaît avec le rendu **Sans thème** ; avec un thème,
passez par **Modèles**.

## Listes BMW

![L'éditeur de listes](../images/studio-listes.png)

Les listes s'affichent dans le menu d'origine de la voiture, avec son apparence. Vous pouvez en créer **six**, choisir leurs mesures, leur
ordre et leur nom. Les flèches à côté d'une mesure la montent ou la descendent, et **Noms des mesures** permet de les renommer. Une liste dont le nom utilise un alphabet non latin est dessinée en plein écran par l'application.

## Alertes

![Les alertes](../images/studio-alertes.png)

Pour l'eau, l'huile et le turbo : **Conserver** ne change pas le réglage de la voiture, **Activer** envoie votre seuil, **Désactiver**
coupe l'alerte après l'import.

| Alerte | Seuil réglable |
|---|---|
| Liquide de refroidissement | 80 à 130 °C |
| Huile moteur | 90 à 160 °C |
| Suralimentation | 0,5 à 4 bar |

Les pages intégrées et les listes signalent le dépassement. Ces alertes ne remplacent pas les voyants de la voiture.

## Exporter vers la voiture

![La fenêtre d'export](../images/studio-export.png)

Choisissez d'abord **l'application installée dans la voiture**. L'export ne contient que le dossier de celle-ci, et votre choix est retenu
pour la fois suivante.

| Application | Fichier sur la clé | Contenu |
|---|---|---|
| **CIC Studio** | `CFW_DATA/cic-studio-s2/` : `screens-default.txt`, `screens.txt` et `screens-2.txt` | Tout : thème, styles, logos, volets et noms |
| **Live Monitor** | `CFW_DATA/n57-monitor/screens.txt` | Les mêmes pages sans styles, pour la 0.9.1 ou plus récente |

Chaque application ne lit que son dossier. Si vous utilisez les deux, faites deux exports.

Les trois écrans sont cochés. Décochez ceux que vous ne voulez pas envoyer : la voiture garde alors les siens. Live Monitor ne lit qu'un fichier : choisissez l'écran à lui donner. Si la clé garde un fichier d'un export précédent, l'éditeur vous
prévient, car la voiture l'importerait aussi.

| Bouton | Résultat |
|---|---|
| **Écrire sur la clé** | Le plus simple : choisissez la clé, les dossiers sont créés tout seuls (Chrome ou Edge sur ordinateur) |
| **screens-default.txt**, **screens.txt**, **screens-2.txt** | Le fichier seul, à placer vous-même sans changer son nom |
| **Télécharger le ZIP** | À extraire à la racine de la clé. Sous Windows : clic droit, **Propriétés**, **Débloquer** d'abord |

Pour CIC Studio, notez le **code de huit caractères**. La voiture affiche le même après l'import, dans **Réglages**, à côté de la configuration utilisée.
Chaque écran a son code.
**Vérifier sur le CIC** montre ce code et deux exemples de référence, pour reconnaître le rendu de Live Monitor de celui de CIC Studio.

L'import remplace **toutes** les pages et toutes les listes de l'écran importé. Pour ajouter une page, gardez votre projet complet et exportez-le
en entier.

**Importer** rouvre un `screens.txt`, un ZIP ou un thème. Un fichier seul remplace l'écran affiché ; un ZIP avec plusieurs fichiers remet
chacun dans son écran. **Ne réenregistrez pas** le fichier avec l'éditeur de Live Monitor : il supprime les
styles et les logos.

**Code** montre le fichier de l'écran affiché pour le modifier à la main. **Vérifier** signale les erreurs avant de l'appliquer.

## Chronos : mesurer ses accélérations

![L'analyse d'une session](../images/studio-chronos.png)

1. Dans la voiture, à l'arrêt, activez **Journal CSV** dans les Réglages.
2. Roulez sur **circuit fermé**.
3. À l'arrêt, choisissez **Exporter les journaux vers USB**.
4. Dans l'éditeur, ouvrez **Chronos > Importer CSV** et choisissez les fichiers `session-*.csv`.

Vous obtenez :

- les temps 0-100, 100-200, 80-120, 0-200 km/h, et une **plage personnalisée** ;
- les freinages, les distances et les forces g longitudinales ;
- les courbes de vitesse et de force g, passage par passage, avec le meilleur temps ; **Voir le passage** zoome dessus ;
- **Exporter CSV** : les résultats de la session choisie, sans position ;
- **CSV sans position** : une copie du journal sans les coordonnées GPS, à utiliser avant de le partager ;
- **Ajouter au CIC** : une page avec vos résultats, figés jusqu'au prochain export.

**Exemple CSV** montre le format attendu, et **Effacer les sessions** vide la page. Une arrivée plus basse que le départ, dans la plage
personnalisée, mesure un freinage.

La voiture sait aussi chronométrer en direct : voir [Dans la voiture](dans-la-voiture.md#performances--les-chronos-en-direct).

Les forces g sont calculées à partir de la vitesse. Ce ne sont pas les mesures d'un capteur.

## Limites à connaître

| Limite | Valeur |
|---|---|
| Pages | 8 |
| Éléments par page | 12, dont 2 cadrans |
| Listes BMW | 6 |
| Dessins de logo différents | 8, de 4 couleurs au maximum |
| Taille du fichier | 96 Ko, dont 16 Ko hors dessin des lettres |
| Thème | 1 pour tout le projet |

L'éditeur prévient avant de les dépasser. Il est **en français uniquement** ; l'[aide en anglais](../en/editor.md) traduit chaque bouton.
