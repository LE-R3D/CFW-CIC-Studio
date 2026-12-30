# Contribuer

**Un problème ou une idée ?** Ouvrez une *issue* avec le formulaire. C'est le plus utile, même sans savoir programmer. Pour un problème
d'installation ou dans la voiture, passez d'abord la [clé de vérification CFW-CIC-USB-CHECK](docs/fr/cle-verification.md) et joignez son rapport.

**Une faille de sécurité ?** Ne passez pas par une *issue* : suivez [SECURITY.md](SECURITY.md).

**Avant d'envoyer une photo ou un journal**, retirez le numéro de châssis (VIN) et la position GPS. Un journal CSV contient les trajets de la
voiture : l'analyseur propose **Download CSV without position**.

**Une modification du code ?**

1. Partez de `main` et créez une branche.
2. Lancez `bash outils/verifier.sh`.
3. Ouvrez une *pull request* qui dit ce qui change et comment vous l'avez essayé : simulation, ou voiture (modèle, moteur, version du CFW).

Règles du projet :

- Le module lit la voiture et n'y écrit jamais. Une requête de diagnostic doit venir d'un profil de lecture déclaré.
- Pas de firmware BMW, de fichier PRG, de clé ni de donnée personnelle dans le dépôt.
- Une simulation n'est pas un essai en voiture : dites toujours lequel des deux a été fait.
- Les contributions sont partagées sous la même licence, [PolyForm Noncommercial 1.0.0](LICENSE.md).
