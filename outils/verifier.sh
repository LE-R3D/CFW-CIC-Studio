#!/usr/bin/env bash
# Tous les tests, puis la compilation pour le CIC. Rien n'est installé dans la voiture.
#   sudo apt-get install -y gcc gcc-14-sh4-linux-gnu libc6-dev-sh4-cross mksh nodejs
#   bash outils/verifier.sh
set -euo pipefail
racine="$(cd "$(dirname "$0")/.." && pwd)"
if [ -z "${CFW_SDK:-}" ]; then
  mkdir -p "$racine/.sdk"
  tar xzf "$racine/outils/sdk/cfw-sdk-0.12.0.tar.gz" -C "$racine/.sdk"
  export CFW_SDK="$racine/.sdk/sdk"
fi
export CFW_APP_CC="${CFW_APP_CC:-$(command -v sh4-linux-gnu-gcc-14)}"
export PATH="$racine/outils/bin:$PATH" PYTHONDONTWRITEBYTECODE=1
cd "$racine/plugin"
bash tests/verify_s2.sh --sh4
cd "$racine/outils/cle-verification"
python3 -m unittest test_cle
cd "$racine/studio"
mkdir -p "$racine/out"
python3 regenerer-studio.py CIC-Studio-source.html "$racine/out/CIC-Studio.html"
echo "Prêt : plugin/out/*.zip et out/CIC-Studio.html"
