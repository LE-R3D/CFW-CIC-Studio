#!/usr/bin/env bash
# Tous les tests, puis la compilation pour le CIC. Rien n'est installé dans la voiture.
#   sudo apt-get install -y gcc gcc-14-sh4-linux-gnu libc6-dev-sh4-cross mksh nodejs
#   bash outils/verifier.sh
set -euo pipefail
racine="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$racine/.sdk"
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
# Le CIC utilise pdksh 5.2.14, qui refuse des scripts que mksh accepte : les tests passent avec lui.
if [ -z "${KSH:-}" ] && [ "$(uname -m)" = x86_64 ]; then
  deb="$racine/.sdk/pdksh.deb"
  [ -f "$deb" ] || curl -fsSL --retry 3 -o "$deb" http://old-releases.ubuntu.com/ubuntu/pool/universe/p/pdksh/pdksh_5.2.14-12_amd64.deb
  echo "a994b1776423ff5ff73e62fc1a8ade2e0226f9a9b42474fa0e58dbd54eed7948  $deb" | sha256sum -c -
  dpkg-deb --fsys-tarfile "$deb" | tar -xO ./bin/ksh > "$racine/.sdk/pdksh"
  chmod 755 "$racine/.sdk/pdksh"
  export KSH="$racine/.sdk/pdksh"
fi
python3 -m unittest test_cle
cd "$racine/studio"
mkdir -p "$racine/out"
python3 regenerer-studio.py CIC-Studio-source.html "$racine/out/CIC-Studio.html"
echo "Prêt : plugin/out/*.zip et out/CIC-Studio.html"
