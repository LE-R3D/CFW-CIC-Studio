# Dans la voiture

[English](../en/in-the-car.md) · [Retour à l'accueil](../../README.md)

Ouvrez **Vehicle Information > CIC Studio**. L'application suit la langue du CIC, ou celle que vous choisissez dans
[Réglages](#les-réglages). Ne réglez rien en conduisant.

> **Avant une mise à jour**, désinstallez CIC Studio, puis redémarrez le CIC : [la marche à suivre](installation.md#mettre-à-jour-désinstaller).

## Le menu

| Ligne | Ce qu'elle ouvre |
|---|---|
| **Vue graphique**, suivie d'un nom et d'un code | Vos pages en plein écran. Le code est celui de l'éditeur : il dit quel fichier est utilisé |
| Vos **listes** | Les valeurs dans la présentation BMW. Sans liste à vous : Conduite, Moteur, FAP ou Essence |
| **Réglages** | Tous les réglages ci-dessous |
| **Performances** | Les chronos en direct |

## La vue graphique

| Action | Molette iDrive |
|---|---|
| Changer de page | Tourner, ou pousser à gauche ou à droite |
| Quitter | Retour |

Les onglets en bas montrent vos pages, puis **Réglages**. Des tirets `--` remplacent une valeur absente ou trop ancienne.

Si Android Auto, la carte ou un menu BMW a recouvert cette vue, elle **se rouvre seule** sur la même page quand vous revenez dans CIC Studio. Après
**Retour**, vous restez dans le menu. Pendant dix minutes, le retour n'attend pas une nouvelle identification du moteur ; rien n'est demandé à la
voiture en attendant, sauf si le journal CSV est actif.

Les **pages intégrées** de Live Monitor (Conduite, Moteur, FAP ou Essence, Courbes) ont des commandes en plus. Elles n'apparaissent que si votre
projet les contient ([Modèles > Pages standard](editeur.md#pages-et-modèles)) :

| Action | Molette iDrive |
|---|---|
| Changer l'affichage de Conduite : cadrans, numérique, barres, minimal | Pousser en haut ou en bas |
| Choisir une valeur sur les autres pages | Pousser en haut ou en bas |
| Voir le détail d'une valeur, avec son maximum | Appuyer |
| Mettre cette valeur dans une courbe | Dans le détail : gauche choisit la place, droite l'y met |

## Les listes BMW

- **Appuyer** sur une valeur affiche les **maximums de la session**, puis les cache.
- La touche **OPTION** ouvre un menu : effacer les maximums, exporter les journaux, activer le journal CSV.
- Une valeur au-delà de votre seuil est suivie du mot **ALERTE**.

## Performances : les chronos en direct

Cette page utilise la vitesse donnée par le CIC. Elle n'interroge pas le moteur et ne demande ni journal ni ordinateur.

- vitesse, accélération en cours en g et en m/s² ;
- pic d'accélération et pic de freinage ;
- accélérations : 0-100, 100-200, 80-120 et 0-200 km/h ;
- freinages : 100-0, 200-100, 80-0 et 130-0 km/h ;
- pour chaque plage : temps, distance et g moyens.

Les mesures se font pendant que cette page ou la vue graphique est affichée, pas dans les listes ni les menus BMW. Leur précision n'a pas encore
été contrôlée dans une voiture.

Appuyez sur la ligne **Derniers temps** ou **Meilleurs temps** pour passer de l'un à l'autre. Une étoile `*` signale une mesure moins précise.
**Effacer cette session** demande une confirmation et ne marche qu'à l'arrêt. Si la voiture ne donne pas sa vitesse au CIC, la page l'indique.

Réservez ces mesures à un circuit fermé. Pour une analyse plus complète, avec courbes, utilisez les
[Chronos de l'éditeur](editeur.md#chronos--mesurer-ses-accélérations).

## Les réglages

| Réglage | Effet |
|---|---|
| **Langue** | Automatique (celle du CIC), ou English, Español, Français, Deutsch, Italiano, Nederlands, Português, Polski. Vos noms et vos titres ne sont pas traduits |
| **Puissance** | CV ou kW |
| **Alerte eau, huile, turbo** | Active votre seuil ; la ligne en dessous le change |
| **Mode nuit** | Assombrit les pages. Visible seulement si vos écrans ont un thème |
| **Configuration** | L'écran utilisé : Par défaut, Écran 1 ou Écran 2. Au départ, M Sport bleu pour les deux premiers et M Sport ambre pour l'écran 2. Rien n'est effacé |
| **Limiter à 30 images/s** (Fluidité) | [Ménage le CIC](charge.md), les aiguilles sont un peu moins fluides |
| **Alerte régime** | Avance de la barre clignotante : sans avance, 0,2, 0,4 (habituel), 0,6 ou 0,8 s |
| **Affichage** | Pour la page intégrée Conduite : cadrans, numérique, barres ou minimal |
| **Second calculateur moteur** | Pour les moteurs qui en ont deux |
| **Journal CSV** | Enregistre toutes les mesures du moteur, la vitesse et la **position** |
| **Exporter les journaux vers USB** | Copie les journaux dans `CFW_DATA/cic-studio-s2/` sur la clé |
| **Effacer les maximums de session** | Remet les maximums à zéro |
| **Importer les écrans depuis l'USB** | Lit `screens-default.txt`, `screens.txt` et `screens-2.txt` dans `CFW_DATA/cic-studio-s2/`, en une fois. S'il en manque, la voiture garde les siens. Avec une erreur dans l'un des trois, rien ne change |
| **Revenir aux écrans d'origine** | Efface vos écrans importés : les trois choix reprennent ceux fournis avec l'application |

En bas, l'application indique le calculateur reconnu et l'état de la liaison.

## Le journal CSV

L'application garde 100 Mo de journaux au plus. L'enregistrement continue même quand vous quittez la page. Pensez à le couper : il écrit dans la mémoire du
CIC toutes les 5 secondes.

**Il contient votre position.** Avant de le partager, faites une copie avec le bouton **CSV sans position** de l'éditeur.
