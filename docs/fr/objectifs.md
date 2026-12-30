# Objectifs à venir

[English](../en/roadmap.md) · [Retour à l'accueil](../../README.md)

> Cette page décrit une **direction**, pas des fonctions disponibles. Rien de ce qui concerne l'affichage tête haute n'est dans CIC Studio ni
> installé dans la voiture d'essai à ce jour.

## La vision

Que chaque écran de la voiture serve à une seule chose :

| Endroit | Rôle visé |
|---|---|
| **Affichage tête haute (HUD)** | Le guidage de Waze : prochaine manœuvre, nom de rue, distance |
| **Haut-parleurs** | La musique, le guidage vocal et les alertes radar de Waze |
| **Écran central** | CIC Studio, avec les valeurs du moteur |
| **En arrière-plan** | Android Auto, qui fait tourner Waze et la musique |

Aujourd'hui, il faut choisir entre voir la navigation et voir le moteur. Le but est d'avoir les deux, sans quitter la route des yeux.

## Où on en est

| Étape | État |
|---|---|
| CIC Studio dans la voiture d'essai | ✅ Fonctionne |
| Android Auto dans la même voiture ([AAPlugin 1.1.3](https://github.com/josemalm32/bmw-cic-androidauto) de josemalm32) | ✅ Fonctionne |
| Guidage d'Android Auto dans le HUD d'origine | 🔎 Étudié, pas installé |
| Les deux ensemble pendant un trajet | ⏳ À essayer |

### La piste retenue pour le HUD

Le projet indépendant [bmw-cic-hud-carplay](https://github.com/Pedro98XX/bmw-cic-hud-carplay) de Pedro98XX (GPL-3.0) envoie le guidage
d'Android Auto vers le HUD d'origine : flèche, rue et distance.

- Sa version **1.4**, pour Android Auto sans CarPlay, est celle à essayer en premier. Son auteur rapporte des essais réussis dans une E61 de 2008
  et une F13 de 2012.
- Il faut un HUD d'origine et une version précise du logiciel du CIC. Celle de la voiture d'essai reste à relever.
- Les **alertes radar ne vont pas dans le HUD** : elles resteraient vocales.
- D'après la lecture du code, les deux modules devraient cohabiter. Aucun essai en voiture ne l'a encore confirmé.

Ce projet reste séparé : son code n'est pas copié ici, et sa licence est différente.

## Les prochaines étapes

**1. Consolider CIC Studio**
- Confirmer dans la voiture le retour depuis Android Auto (0.9.15) et la taille des courbes (0.9.16).
- Confirmer les corrections des cylindres 5 et 6.
- Recueillir des essais sur d'autres voitures et d'autres moteurs.

**2. Essayer le HUD**
- Relever la version du logiciel du CIC.
- Vérifier qu'il existe un moyen de revenir en arrière avant toute installation.
- Installer la version 1.4 et la tester seule, à l'arrêt puis sur route.

**3. Faire marcher l'ensemble**
- Android Auto en arrière-plan, CIC Studio à l'écran, guidage dans le HUD.
- Mesurer la fluidité. Android Auto demande beaucoup au CIC ; limiter son nombre d'images par seconde est une piste.

**4. Rendre le projet plus accessible**
- L'éditeur en anglais.
- Des configurations partagées par les utilisateurs.

L'ordre peut changer, et aucune date n'est promise. Une idée ? Ouvrez une **Issue** avec le formulaire « Idée ».
