#!/usr/bin/env bash
# Millions d'instructions SH4 par seconde pour une page. Une simulation : ni vitesse ni température d'un vrai CIC.
#   mesurer.sh preparer                          compile l'hôte et le compteur dans $BANC
#   mesurer.sh <dossier de app.so> <screens.txt|-> <page> <secondes> [eco] [VAR=1]
#     -       : l'écran fourni avec l'application
#     VAR     : STILL (valeurs stables), HIDE (page masquée), LIST (liste BMW)
# BANC : dossier de travail avec sdk/ (outils/sdk extrait), lvgl-8.3.11/, et qemu-plugin.h de QEMU 8.2.
# QEMU : un qemu-sh4 8.2 compilé avec --enable-plugins ; celui d'Ubuntu ne l'a pas.
set -euo pipefail
ici=$(cd "$(dirname "$0")" && pwd);BANC=${BANC:-/tmp/banc-charge};cd "$BANC"
if [ "${1:-}" = preparer ];then
 export F="-O2 -std=gnu99 -w -DLV_CONF_INCLUDE_SIMPLE -DLV_LVGL_H_INCLUDE_SIMPLE -isystem $BANC/sdk/sdk/include -I$BANC/lvgl-8.3.11"
 mkdir -p o;find lvgl-8.3.11/src/ -name '*.c' | xargs -P4 -I{} sh -c 'sh4-linux-gnu-gcc-14 $F -c {} -o o/$(echo {} | tr / _).o'
 sh4-linux-gnu-gcc-14 $F -rdynamic "$ici/hote.c" o/*.o -Wl,--no-as-needed -lm -ldl -lpthread -o hote
 gcc -O2 -fPIC -shared $(pkg-config --cflags glib-2.0) -I. "$ici/compteur.c" -o compteur.so;exit
fi
app=$(realpath "$1");ecrans=$2;page=$3;t=$4;d=$(mktemp -d "$BANC/essai.XXXX");mkdir "$d/data" "$d/usb" "$d/shots";cp -r "$app" "$d/asset"
[ "$ecrans" = - ] || cp "$ecrans" "$d/data/screens.txt"
var=A=1;for x in "${@:5}";do if [ "$x" = eco ];then printf 'N57SETTINGS 5\nunits_cv 1\nfavorites 0 1 2\nlimits 0.00 0.00 0.00\nlayout 0\nnight 0\neco 1\n' >"$d/data/settings.ini";else var=$x;fi;done
cd "$d";env "$var" "${QEMU:-qemu-sh4}" -L /usr/sh4-linux-gnu -plugin "$BANC/compteur.so" "$BANC/hote" asset/app.so 1280 "$page" image $((t*1000)) >sortie.txt 2>compte.txt
python3 - "$t" <<'P'
import re,sys
n=[int(x) for x in re.findall(r'INSN (\d+)',open('compte.txt').read())];s=open('sortie.txt').read();s=s[s.find('MARK'):]
print('M instructions/s :',round(n[1]/1e6/int(sys.argv[1]),1),'| images/s :',re.findall(r'perf: fps=([\d.]+)',s),'|',re.findall(r'COUNT.*',s)[0])
P
echo "$d"
