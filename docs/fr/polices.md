# Écrire en russe, arabe, chinois ou japonais

[English](../en/fonts.md) · [Retour à l'accueil](../../README.md)

![Pages avec des noms en russe, arabe, chinois et japonais](../images/polices.png)

*La jauge d'huile nommée en russe, arabe, chinois et japonais. Images calculées par le code de l'application, pas des photos du CIC.*

## En une minute

L'application n'a que des lettres latines dans ses polices. Pour les autres écritures, **l'éditeur dessine chaque lettre utilisée et joint ces
petites images à `screens.txt`**. Il n'y a donc **aucune police à installer** et rien n'est modifié dans le système BMW.

```mermaid
flowchart LR
  A["Vous tapez un nom<br/>dans l'éditeur"] --> B["L'éditeur dessine<br/>les lettres manquantes"]
  B -->|"screens.txt"| C["CIC Studio garde<br/>ces images"]
  C --> D["La page les affiche<br/>à la taille voulue"]
```

## Utilisation

1. Dans l'éditeur, sélectionnez un élément et tapez votre texte dans **Nom affiché**.
2. Exportez pour **CIC Studio**, version **0.9.9 ou plus récente**.
3. Dans la voiture : **Réglages > Importer les écrans depuis l'USB**.

Vous pouvez nommer les éléments, les courbes, les lignes d'un volet, les pages et les listes. La langue du CIC n'a pas d'importance.

## Comment chaque écriture est traitée

| Écriture | Ce que fait l'éditeur | Police utilisée sous Windows | Poids moyen par lettre différente |
|---|---|---|---|
| Français, anglais, allemand | Rien : ces lettres sont déjà dans l'application | Barlow, avec un thème | 0 |
| Russe | Dessine chaque lettre | Segoe UI | 0,3 Ko |
| Arabe | Choisit la forme liée de chaque lettre, puis range le texte de droite à gauche | Segoe UI | 0,25 Ko |
| Japonais | Dessine chaque signe, avec la variante japonaise si le nom contient des kanas | Yu Gothic ou Meiryo | 0,55 à 0,7 Ko |
| Chinois | Dessine chaque idéogramme, en variante simplifiée | Microsoft YaHei | 0,7 Ko |

Une lettre employée dix fois n'est enregistrée qu'une fois. Le dessin vient des polices **de l'appareil où vous créez le projet** : il peut
varier un peu d'un ordinateur à l'autre. Un fichier importé garde ses dessins.

## Dans les listes

Le menu BMW écrit avec sa propre police, qui peut ne pas avoir ces lettres. Une liste qui en contient fonctionne donc ainsi :

- dans le menu BMW, elle porte un **titre en lettres latines**, que vous choisissez dans l'éditeur (**Titre dans le menu BMW**) ;
- une fois ouverte, **CIC Studio la dessine en plein écran**. La molette fait défiler, un appui montre les maximums, **BACK** revient.

Les listes en lettres latines restent de vraies listes BMW.

## Limites

| Limite | Valeur |
|---|---|
| Lettres différentes dans un projet | 320, ou environ 120 idéogrammes, plus lourds |
| Longueur d'un nom | 95 octets : environ 47 lettres russes, 31 lettres arabes ou 31 signes chinois ou japonais |
| Taille du fichier | 96 Ko, dont 16 Ko sans les dessins des lettres |

- **CIC Studio seulement.** Live Monitor ne sait pas afficher ces lettres. L'éditeur les retire de l'export pour Live Monitor.
- **Vos noms seulement.** Les réglages, les unités et les noms habituels suivent la langue de l'application, choisie parmi huit dans les Réglages.
- **Très grandes tailles.** Les lettres sont dessinées en 32 pixels. Beaucoup agrandies, elles deviennent un peu floues.
- **Signes communs au chinois et au japonais.** Un seul dessin est gardé par signe et par projet.
- **Arabe.** Les voyelles brèves (diacritiques) sont retirées. Écrivez les nombres avec 0 à 9 : jusqu'à la version 0.9.14 comprise, les
  chiffres orientaux (٠ à ٩) s'affichent dans l'ordre inverse.
- **Hindi, thaï et écritures voisines.** Leurs signes combinés ne sont pas gérés correctement.

## Problèmes courants

| Ce que vous voyez | Cause probable |
|---|---|
| Import refusé, « mot inconnu », « fichier trop grand » ou « ligne mal placée » | Module trop ancien, ou fichier importé dans Live Monitor |
| Carrés à la place des lettres dans l'éditeur | L'ordinateur n'a pas de police pour cette écriture : ajoutez la langue dans Windows |
| « Trop de lettres différentes » à l'export | Raccourcissez ou retirez des noms |

## Ce qui a été vérifié

Les tests automatiques dessinent des noms en sept langues, avec et sans thème, sur les deux largeurs d'écran, et le module compilé pour le
CIC a été essayé en simulation. **Le propriétaire de la voiture d'essai a vu
ces écritures s'afficher sur son CIC** (30 décembre 2026).

Format des lignes `#L3G` et `#L3L` : [`plugin/docs/screens.md`](../../plugin/docs/screens.md#names-and-sizes-since-098).
