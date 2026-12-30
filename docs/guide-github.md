# Comprendre ce dépôt GitHub

Un dépôt est un dossier en ligne qui garde toutes les versions de tous ses fichiers. Rien ne se perd : on peut toujours revenir en arrière.

## Les mots à connaître

| Mot | Ce que c'est |
|---|---|
| **Repository** (dépôt) | Le dossier du projet |
| **Commit** | Un enregistrement daté, avec une phrase qui dit ce qui change |
| **Branch** (branche) | Une copie de travail. `main` est la version de référence |
| **Pull request** (PR) | Une proposition de modification, à relire avant de l'ajouter à `main` |
| **Merge** | Accepter cette proposition |
| **Issue** | Un problème signalé ou une idée, avec sa discussion |
| **Release** | Une version prête à télécharger |

## Les onglets

- **Code** : les fichiers et le mode d'emploi.
- **Issues** : les messages des utilisateurs.
- **Pull requests** : les corrections qui attendent un accord.
- **Actions** : les tests automatiques. Coche verte, tout passe ; croix rouge, quelque chose est cassé.
- **Releases** (à droite, dans Code) : les versions à télécharger.

## Le chemin d'un problème

1. Un utilisateur remplit le formulaire dans **Issues**. Si le problème vient de la voiture ou de l'installation, il y joint le rapport de la
   [clé de vérification CFW-CIC-USB-CHECK](fr/cle-verification.md).
2. Le problème est trié : bug, question ou idée. S'il manque une information, comme ce rapport, elle est demandée.
3. La correction est préparée dans une branche et testée en simulation.
4. Une **pull request** la présente. Le propriétaire l'accepte avec le bouton **Merge**, ou demande un changement.
5. Quand assez de corrections sont prêtes, le propriétaire donne son accord et une nouvelle **release** est publiée.
6. L'issue est fermée avec le numéro de la version qui corrige le problème.
