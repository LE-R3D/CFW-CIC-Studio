# Comment le projet fonctionne

[English](../en/how-it-works.md) · [Retour à l'accueil](../../README.md)

## L'idée en une minute

Le calculateur du moteur connaît des dizaines de valeurs que BMW n'affiche pas. CIC Studio les lit et les montre sur l'écran d'origine, avec
une présentation que vous dessinez vous-même.

```mermaid
flowchart LR
  A["Éditeur HTML<br/>sur l'ordinateur"] -->|"screens.txt sur clé USB"| B["Application CIC Studio<br/>dans le CIC"]
  B -->|"demande de lecture"| C["CFW<br/>service de diagnostic"]
  C --> D["Calculateurs<br/>moteur, ICM, VTG"]
  D -->|"valeurs"| C
  C --> B
  B --> E["Écran BMW"]
  B -->|"journal CSV"| A
```

## Les trois briques

| Brique | Rôle | Auteur |
|---|---|---|
| **CFW** | Permet d'ajouter des applications au CIC, leur donne l'écran, la molette et l'accès au diagnostic | josemalm32 |
| **Application CIC Studio** (`plugin/`) | Lit les valeurs et dessine les pages | Ce projet, d'après Live Monitor de josemalm32 |
| **Éditeur CIC Studio HTML** (`studio/`) | Crée les pages sur l'ordinateur | Ce projet, d'après Live Monitor de josemalm32 |

## Le trajet d'un écran

1. L'éditeur écrit chaque écran dans un petit fichier texte : `screens-default.txt`, `screens.txt` et `screens-2.txt`.
2. La voiture contrôle entièrement chaque fichier avant d'en accepter un. Une erreur et rien ne change.
3. Une copie est gardée dans le CIC. La clé peut être retirée.

L'éditeur contient le code de dessin de l'application, traduit pour le navigateur. C'est pourquoi l'aperçu ressemble à la voiture.

## Le trajet d'une valeur

1. À l'ouverture d'une vue, l'application demande au moteur de s'identifier et choisit le profil correspondant parmi 85.
2. Elle ne demande que les mesures **visibles à l'écran**, pour qu'elles arrivent plus vite.
3. Les aiguilles avancent régulièrement d'une valeur à la suivante.
4. Quand vous quittez la vue, elle cesse de lire, sauf si un journal CSV est en cours.

## Sécurité

- **Lecture seule.** Les profils ne contiennent que des demandes de lecture. Rien n'est codé, effacé ou commandé dans les calculateurs.
- **Application isolée.** Elle tourne à part. Si elle s'arrête, l'interface BMW continue.
- **Caméra et radar de recul prioritaires.** Le CIC reprend l'écran quand il en a besoin.
- **Données privées.** L'éditeur garde tout dans le navigateur. Un journal CSV peut contenir votre position : ne le publiez pas tel quel.
- **En roulant.** Ne réglez rien en conduisant.
- **Peu de charge.** L'application a été allégée pour ménager le CIC : voir l'[étude](charge.md).

## Ce que CIC Studio ne fait pas

- Afficher la carte, Android Auto ou la musique dans une de ses pages, ou les ouvrir par un bouton : CFW ne donne pas cet accès.
- Lire le niveau d'huile ou la pression des pneus.
- Effacer des défauts ou lancer une régénération.

## Pour les développeurs

- [`plugin/docs/architecture.md`](../../plugin/docs/architecture.md) : organisation du code.
- [`plugin/docs/screens.md`](../../plugin/docs/screens.md) : format de `screens.txt`.
- [`plugin/docs/validation.md`](../../plugin/docs/validation.md) : ce qui a été vérifié, version par version.
- [`CONTRIBUTING.md`](../../CONTRIBUTING.md) : proposer une modification.
