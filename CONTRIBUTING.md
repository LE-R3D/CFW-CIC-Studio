# Contribuer

**Un problème ou une idée ?** Ouvrez une *issue* avec le formulaire. C'est le plus utile, même sans savoir programmer. Pour un problème
d'installation ou dans la voiture, passez d'abord la [clé de vérification CFW-CIC-USB-CHECK](docs/fr/cle-verification.md) et joignez son rapport.

**Une faille de sécurité ?** Ne passez pas par une *issue* : suivez [SECURITY.md](SECURITY.md).

**Avant d'envoyer une photo ou un journal**, retirez le numéro de châssis (VIN) et la position GPS. Un journal CSV contient les trajets de la
voiture : l'analyseur propose **Download CSV without position**.

**Une modification du code ?** Les *pull requests* sont ouvertes à tous. Faites-en une par sujet, et pour un grand changement, décrivez d'abord
votre idée dans une *issue*. Dites comment vous l'avez essayée : simulation, ou voiture (modèle, moteur, version du CFW).

**Qui décide ?** Chaque *issue* et chaque *pull request* est étudiée, puis le propriétaire accepte ou refuse.
Rien n'entre dans le projet sans son accord, et personne d'autre ne peut modifier le dépôt. La [licence](LICENSE.md) vous permet aussi de travailler
sur votre propre copie, sans usage commercial.

Règles du projet :

- Le module lit la voiture et n'y écrit jamais. Une requête de diagnostic doit venir d'un profil de lecture déclaré.
- Pas de firmware BMW, de fichier PRG, de clé ni de donnée personnelle dans le dépôt.
- Une simulation n'est pas un essai en voiture : dites toujours lequel des deux a été fait.
- Ce que vous proposez est partagé sous la même licence, [PolyForm Noncommercial 1.0.0](LICENSE.md).

## English

- **A problem or an idea?** Open an *issue* with the form. For the installation or the car, run the
  [CFW-CIC-USB-CHECK stick](docs/en/check-stick.md) first and attach its report. For a vulnerability, follow [SECURITY.md](SECURITY.md) instead.
- **Before sending a photo or a log**, remove the VIN and the GPS position.
- **A code change?** Pull requests are open to everyone, one topic each. For a large change, open an *issue* first. Say how you tested it:
  simulation, or car (model, engine, CFW version).
- **Who decides?** Every *issue* and *pull request* is studied, then the owner accepts or declines it. Nobody else can change this
  repository.
- **Rules:** the app reads the car and never writes to it; a diagnostic request must come from a declared read-only profile; no BMW firmware, PRG
  file, key or personal data; what you propose is shared under the same licence, [PolyForm Noncommercial 1.0.0](LICENSE.md).
