#!/bin/ksh
# CFW-CIC-USB-CHECK : clé de vérification pour CFW et CIC Studio. Le CIC lance ce fichier, codé, quand la clé est
# insérée et que le CIC a fini de démarrer.
#
# Il LIT le CIC et n'écrit que dans /tmp (mémoire vive) et sur la clé. Rien n'est installé : ni
# flash, ni disque, ni codage, ni calculateur. Il ne remonte jamais une partition.
#   1. contrôles (flash, disque, identifiants des plugins, affichage) ;
#   2. RAPPORT-nnn.TXT écrit sur la clé, puis relu et comparé ;
#   3. redémarrage du CIC, seulement si le rapport relu est identique.
# Un résultat déjà présent sur la clé ne redémarre pas le CIC une deuxième fois : pas de boucle.
#
# ksh du CIC (pdksh) : pas de fonction du nom d'un de ses alias (stop, local, type, r...), pas de « case » dans $( ), pas de mkdir -p, ni sed, ni cat, ni printf. Les textes du
# rapport et de l'écran sont en ASCII, sans barre oblique inverse. /tmp y est /dev/shmem, qui n'a pas de
# dossiers et n'est pas fait pour ajouter à la fin d'un fichier : le rapport grandit dans des variables.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/opt/bin:/mnt/EFS_RO/bin:/proc/boot
export PATH
umask 022
VERSION=@VERSION@
EFS=/mnt/EFS_RO
HDD=/mnt/hbdebug
HBUSER=/mnt/hbuser
HMI=/usr/Hmi/bin/HmiMain
T=/tmp/cicverif
USBS="/fs/usb0 /fs/usb1 /fs/usb2 /mnt/usb0 /mnt/usb1 /fs/umass0 /fs/umass1 /mnt/umass*"
PLUG=$EFS/Hmi/data/ro/Plugins
CFW=$HDD/cicfw
V=$T.tool
SPL=$T.splash
PROG=$T.prog
OWN=$T.owner
SERR=$T.serr
FLASH_KB=64       # MIN_FREE_KB de l'installateur de CFW
HDD_KB=4096       # CFW (1,2 Mo), CIC Studio (1,2 Mo) et la copie provisoire
MAX=20            # rapports, donc redémarrages, par clé
SPLPID=
BAD=0
DOUBT=0
CODES=
FR=; EN=; RAW=; WFR=; WEN=
NL="
"

# Avant les fonctions : si le ksh refuse la suite, la clé garde quand même une trace et l'erreur.
USB=
for U in "${0%/*}" $USBS; do
 if [ -f "$U/VERIFICATION/cfwtool" ]; then USB=$U; break; fi
done
[ -n "$USB" ] || exit 0
PAY=$USB/VERIFICATION
TRACE=$PAY/EN-COURS.TXT
JOURNAL=$PAY/JOURNAL.TXT
echo "CLE LUE PAR LE CIC / STICK READ BY THE CIC, $VERSION" > "$JOURNAL" || exit 80
sync
exec 2>> "$JOURNAL"

flush() { /bin/sync 2>/dev/null; sync 2>/dev/null; }
prog() { echo "$*" > "$PROG"; }
trace() { echo "$*" >> "$TRACE"; flush; }
# say "francais" "english" : une ligne dans chaque langue
say() { FR="$FR$1$NL"; EN="$EN$2$NL"; }
raw() { RAW="$RAW$*$NL"; }
# res OK|DOUTE|NON CODE "francais" "english" ["que faire" "what to do"]
res() {
 CODES="$CODES $2:$1"
 case "$1" in
  OK) say "[ OK ]  $3" "[ OK ]  $4"; return 0;;
  DOUTE) DOUBT=$((DOUBT + 1)); FA="A CONFIRMER"; EA="TO CONFIRM";;
  *) BAD=$((BAD + 1)); FA="NON"; EA="NO";;
 esac
 say "[$FA]  $3" "[$EA]  $4"
 WFR="$WFR - $3$NL"; WEN="$WEN - $4$NL"
 if [ -n "$5" ]; then
  say "        Que faire : $5" "        What to do: $6"
  WFR="$WFR   Que faire : $5$NL"; WEN="$WEN   What to do: $6$NL"
 fi
}
# free_kb DOSSIER : FREE et USED en Kio, vides si df n'est pas lisible. Même lecture que CFW.
free_kb() {
 FREE=; USED=
 df -k "$1" > $T.df 2>/dev/null
 while read A B C D E; do
  case "$D" in *[!0-9]*|"") ;; *) FREE=$D; USED=$C;; esac
 done < $T.df
 raw "df $1 free=${FREE:-?} used=${USED:-?}"
}
# size_of FICHIER : SIZE en octets, vide si illisible
size_of() {
 SIZE=
 set -- $(ls -l "$1" 2>/dev/null)
 case "$5" in *[!0-9]*|"") ;; *) SIZE=$5;; esac
}
splash_end() {
 [ -n "$SPLPID" ] || return 0
 N=0
 while kill -0 "$SPLPID" 2>/dev/null && [ "$N" -lt 10 ]; do sleep 1; N=$((N + 1)); done
 kill "$SPLPID" 2>/dev/null
 [ -f "$OWN" ] && "$SPL" --restore "$OWN" >/dev/null 2>&1
 SPLPID=
}
clean() { rm -f "$V" "$SPL" "$PROG" "$OWN" "$SERR" $T.df $T.id $T.ids $T.rep $T.fp; }
finish() {
 trap '' HUP INT TERM
 splash_end
 clean
 flush
}
# arret CODE "ecran" : fin sans redémarrage
arret() {
 trace "ARRET $1"
 prog "ERR $2"
 exit "$1"
}

splash_start() {
 SCREEN=
 SOK=0
 if [ "$SKIP" = 1 ]; then return 0; fi
 trace "ECRAN"
 cp "$PAY/cfwsplash" "$SPL" && chmod 755 "$SPL" && "$V" verify "$SPL" "$PAY/cfwsplash" || return 0
 prog "10 VERIFICATION SEULE / CHECK ONLY, NOTHING IS INSTALLED"
 LD_LIBRARY_PATH=/usr/lib:/lib:/lib/dll:/proc/boot:$LD_LIBRARY_PATH "$SPL" --progress "$PROG" --owner "$OWN" </dev/null >/dev/null 2>"$SERR" &
 SPLPID=$!
 # Encore là après trois secondes, avec la surface prise au layermanager : il dessine.
 N=0
 while [ "$N" -lt 3 ]; do sleep 1; N=$((N + 1)); done
 if kill -0 "$SPLPID" 2>/dev/null && [ -f "$OWN" ]; then SOK=1; fi
 if [ -f "$SERR" ]; then
  while IFS= read -r LINE; do
   raw "ecran: $LINE"
   case "$LINE" in
    "CIC display "*) SCREEN=${LINE#CIC display }; SCREEN=${SCREEN%% *};;
   esac
  done < "$SERR"
 fi
 trace "ECRAN_FIN $SOK"
}

check_hmi() {
 trace "HMI"
 # HmiMain n'est pas toujours visible : absent de la 535d d'essai (2026-12-30), où CFW fonctionne. Son absence
 # ne prouve donc rien ; c'est le dossier des plugins qui dit si CFW peut s'ajouter.
 BUILD=
 if [ -f "$HMI" ]; then BUILD=$("$V" hmibuild "$HMI" 2>/dev/null); else raw "HmiMain non visible: $HMI"; fi
 SRC=fichier
 case "$BUILD" in
  B[01][0-9][0-9][0-9]-*) ;;
  *)
   BUILD=; SRC=
   if [ -f "$HDD/aap/hmi_profile.txt" ]; then
    read BUILD < "$HDD/aap/hmi_profile.txt"; BUILD=${BUILD%% *}
    case "$BUILD" in B[01][0-9][0-9][0-9]-*) SRC=androidauto;; *) BUILD=;; esac
   fi;;
 esac
 DSP=
 F="$EFS/DSP/DM642/dvd_dm642.bin"
 if [ -f "$F" ]; then
  size_of "$F"; DSP=$SIZE
 fi
 raw "build=${BUILD:-?} source=${SRC:-aucune} dsp=${DSP:-?}"
 CODES="$CODES build=${BUILD:-?} dsp=${DSP:-?}"
 case "$BUILD" in
  B0[0-8]*|B090[0-8]*)
   res DOUTE BUILD "CIC HIGH, version $BUILD : plus ancienne que celles connues de CFW." "CIC HIGH, build $BUILD: older than the ones CFW knows." \
    "demander sur la page de CFW avant d'installer." "ask on the CFW page before installing.";;
  B0909-500-*|B091[0-2]-500-*|B100[1-8]-500-*)
   FIRST=138
   res OK BUILD "CIC HIGH, version $BUILD (2009-2010, prise en charge par CFW)." "CIC HIGH, build $BUILD (2009-2010, supported by CFW).";;
  B*) res OK BUILD "CIC HIGH, version $BUILD." "CIC HIGH, build $BUILD.";;
  *)
   case "$DSP" in
    2363004|2356132|2362340|2362232|3112420|3448740)
     res OK BUILD "CIC HIGH recent (reconnu par son fichier DSP de $DSP octets)." "Newer CIC HIGH (told by its DSP file of $DSP bytes).";;
    *)
     FIRST=138
     if [ "$HAVE" = 1 ]; then
      res OK BUILD "La version du CIC ne se lit pas, ce qui est courant. CFW est deja installe sur ce CIC." "The build of the CIC cannot be read, which is common. CFW is already installed on this CIC."
      return 0
     fi
     res DOUTE BUILD "La version du CIC ne se lit pas, ce qui est courant." "The build of the CIC cannot be read, which is common." \
      "utiliser CFW 0.12.3 ou plus recent, qui gere ce cas. Sinon les applications peuvent manquer dans les menus." \
      "use CFW 0.12.3 or newer, which handles this. Otherwise the apps can be missing in the menus.";;
   esac;;
 esac
}

check_cfw() {
 trace "CFW"
 HAVE=0; CV=; AV=
 if [ -f "$PLUG/CFW/CFW.so" ] && [ -f "$CFW/runtime.so" ]; then
  HAVE=1
  if [ -f "$CFW/logs/framework.log" ]; then
   N=0
   while [ "$N" -lt 4000 ] && IFS= read -r LINE; do
    N=$((N + 1))
    case "$LINE" in *"attach"*"CFW "[0-9]*) CV=${LINE##*CFW }; CV=${CV%%[!0-9.]*};; esac
   done < "$CFW/logs/framework.log"
  fi
  size_of "$CFW/runtime.so"
  raw "runtime.so=${SIZE:-?}"
  if [ -z "$CV" ] && [ "$SIZE" = 64316 ]; then CV=0.12.0; fi   # journal absent : la taille de cette version
  if [ -n "$CV" ]; then say "[INFO]  CFW est deja installe (version $CV)." "[INFO]  CFW is already installed (version $CV)."
  else say "[INFO]  CFW est deja installe." "[INFO]  CFW is already installed."; fi
  case "$CV" in
   0.[0-9]|0.[0-9].*|0.1[01]|0.1[01].*) say "        CIC Studio demande CFW 0.12.0 ou plus recent : mettre CFW a jour d'abord." "        CIC Studio asks for CFW 0.12.0 or newer: update CFW first.";;
  esac
  if [ -f "$CFW/apps/cic-studio-s2/active" ]; then
   read AV < "$CFW/apps/cic-studio-s2/active"; AV=${AV%%[!A-Za-z0-9._-]*}
   say "[INFO]  CIC Studio est deja installe (version $AV)." "[INFO]  CIC Studio is already installed (version $AV)."
  fi
 else
  say "[INFO]  CFW n'est pas installe." "[INFO]  CFW is not installed."
 fi
 raw "cfw=$HAVE version=${CV:-?} studio=${AV:-aucun}"
 CODES="$CODES cfw=$HAVE/${CV:-?} studio=${AV:-0}"
}

check_flash() {
 trace "FLASH"
 if [ ! -d "$PLUG" ]; then
  res NON PLUGINS "Le dossier des plugins BMW n'existe pas dans la flash." "The BMW plugin folder does not exist in the flash." \
   "aucun : CFW ne peut pas s'ajouter aux menus de ce CIC." "nothing: CFW cannot be added to the menus of this CIC."
  return 0
 fi
 res OK PLUGINS "Dossier des plugins BMW present." "BMW plugin folder present."
 free_kb "$EFS"
 CODES="$CODES flash=${FREE:-?}/${USED:-?}"
 if [ -z "$FREE" ]; then
  res DOUTE FLASH "Place libre dans la flash : illisible." "Free space in the flash: cannot be read."
 elif [ "$FREE" -ge "$FLASH_KB" ]; then
  res OK FLASH "Flash : $FREE Kio libres, CFW en demande $FLASH_KB." "Flash: $FREE KiB free, CFW asks for $FLASH_KB."
 elif [ "$HAVE" = 1 ]; then
  res DOUTE FLASH "Flash : $FREE Kio libres. CFW fonctionne deja, mais sa mise a jour en demande $FLASH_KB." "Flash: $FREE KiB free. CFW already works, but updating it asks for $FLASH_KB."
 else
  res NON FLASH "Flash : $FREE Kio libres seulement, CFW en demande $FLASH_KB." "Flash: only $FREE KiB free, CFW asks for $FLASH_KB." \
   "retirer un plugin inutile avec son propre desinstallateur, puis refaire la verification." "remove a plugin you do not use with its own uninstaller, then check again."
 fi
}

check_hdd() {
 trace "DISQUE"
 if [ ! -d "$HDD" ]; then
  res NON HDD "Le dossier du disque dur ou CFW s'installe n'existe pas ($HDD)." "The hard disk folder where CFW is installed does not exist ($HDD)." \
   "verifier le disque dur du CIC." "check the hard disk of the CIC."
  return 0
 fi
 free_kb "$HDD"
 if [ ! -w "$HDD" ]; then
  res DOUTE HDD "Le disque dur semble en lecture seule." "The hard disk seems to be read-only." "verifier l'etat du disque dur du CIC." "check the state of the hard disk of the CIC."
 elif [ -z "$FREE" ]; then
  res DOUTE HDD "Place libre sur le disque dur : illisible." "Free space on the hard disk: cannot be read."
 elif [ "$FREE" -ge "$HDD_KB" ]; then
  res OK HDD "Disque dur : $FREE Kio libres, CFW et CIC Studio en demandent $HDD_KB." "Hard disk: $FREE KiB free, CFW and CIC Studio ask for $HDD_KB."
 elif [ -n "$AV" ]; then
  res DOUTE HDD "Disque dur : $FREE Kio libres. CIC Studio est installe, mais une mise a jour en demande $HDD_KB." "Hard disk: $FREE KiB free. CIC Studio is installed, but an update asks for $HDD_KB."
 else
  res NON HDD "Disque dur : $FREE Kio libres seulement, il en faut $HDD_KB." "Hard disk: only $FREE KiB free, $HDD_KB are needed." \
   "faire de la place dans $HDD, puis refaire la verification." "make room in $HDD, then check again."
 fi
}

check_ids() {
 trace "PLUGINS"
 [ -d "$PLUG" ] || return 0
 KEEP=0
 [ -f "$CFW/menu/connector" ] && read KEEP < "$CFW/menu/connector"
 case "$KEEP" in ''|*[!0-9]*) KEEP=0;; esac
 "$V" connector $T.id auto "$FIRST" "$KEEP" 17 "$PLUG" "$HBUSER"/*/ro/Plugins > $T.ids 2>&1
 RC=$?
 OTHERS=; FULL=0
 while IFS= read -r LINE; do
  raw "$LINE"
  case "$LINE" in "PLUGIN_ID "*) OTHERS="$OTHERS ${LINE#PLUGIN_ID }";; CONNECTOR_NO_FREE_RANGE) FULL=1;; esac
 done < $T.ids
 CODES="$CODES ids=$OTHERS"
 if [ "$RC" != 0 ] && [ "$FULL" = 0 ]; then
  res DOUTE IDS "Les numeros des autres plugins n'ont pas pu etre lus." "The numbers of the other plugins could not be read."
 elif [ "$RC" != 0 ]; then
  res NON IDS "Il n'y a pas 17 numeros de plugin libres a la suite pour CFW." "There are not 17 free plugin numbers in a row for CFW." \
   "retirer un plugin, puis refaire la verification." "remove a plugin, then check again."
 else
  res OK IDS "Les autres plugins laissent assez de numeros libres pour CFW." "The other plugins leave enough free numbers for CFW."
 fi
}

check_screen() {
 CODES="$CODES ecran=$SOK/${SCREEN:-?}"
 if [ "$SKIP" = 1 ]; then
  res DOUTE ECRAN "Affichage non essaye : le controle precedent s'etait arrete a cet endroit." "Display not tried: the previous check had stopped there." \
   "si la cle avait ete retiree trop tot, refaire la verification." "if the stick had been taken out too early, check again."
 elif [ "$SOK" != 1 ]; then
  res DOUTE ECRAN "L'essai d'affichage par-dessus l'ecran BMW n'a pas abouti." "The test of drawing over the BMW screen did not succeed." \
   "fermer Android Auto ou CIC Studio, revenir au menu BMW et refaire la verification." "close Android Auto or CIC Studio, go back to the BMW menu and check again."
 else
  case "$SCREEN" in
   1280x480|800x480) res OK ECRAN "Affichage par-dessus l'ecran BMW : essaye, il fonctionne ($SCREEN)." "Drawing over the BMW screen: tried, it works ($SCREEN).";;
   "") res OK ECRAN "Affichage par-dessus l'ecran BMW : essaye, il fonctionne." "Drawing over the BMW screen: tried, it works.";;
   *) res DOUTE ECRAN "L'affichage fonctionne, mais en $SCREEN. CIC Studio est fait pour 1280x480 et 800x480." "Drawing works, but at $SCREEN. CIC Studio is made for 1280x480 and 800x480.";;
  esac
 fi
}

report() {
 echo "CFW-CIC-USB-CHECK : VERIFICATION POUR CFW ET CIC STUDIO / CHECK FOR CFW AND CIC STUDIO"
 echo "Cle / stick $VERSION - rapport / report $NNN"
 [ -n "$DAY" ] && echo "$DAY"
 echo ""
 echo "================ FRANCAIS ================"
 echo ""
 echo "RESULTAT : $VFR"
 echo "$WFR"
 echo "DETAIL"
 echo "$FR"
 echo "NON CONTROLE PAR CETTE CLE"
 echo " - REMOTE_HMI doit etre sur aktiv : a verifier avec un logiciel de codage BMW."
 echo " - Le calculateur moteur, donc la liste des mesures disponibles."
 echo "Compatible veut dire que les conditions connues sont reunies, pas que tout est garanti."
 echo "Rien n'a ete installe ni modifie dans le CIC. Ce rapport ne contient ni VIN ni position GPS."
 echo ""
 echo "================ ENGLISH ================"
 echo ""
 echo "RESULT: $VEN"
 echo "$WEN"
 echo "DETAILS"
 echo "$EN"
 echo "NOT CHECKED BY THIS STICK"
 echo " - REMOTE_HMI must be aktiv: check it with BMW coding software."
 echo " - The engine ECU, and so the list of the measures you will get."
 echo "Compatible means that the known conditions are met, not that everything is guaranteed."
 echo "Nothing was installed or changed in the CIC. This report has no VIN and no GPS position."
 echo ""
 echo "================ TECHNIQUE / TECHNICAL ================"
 echo "$RAW"
 echo "FIN DU RAPPORT / END OF REPORT"
}
# save SOURCE DESTINATION : copie sur la clé, puis relecture et comparaison
save() {
 cp "$1" "$2" 2>/dev/null || return 1
 flush
 "$V" verify "$1" "$2"
}

main() {
 FIRST=0; FREE=; USED=; AV=; HAVE=0
 clean
 # Un essai coupé avant la fin a laissé sa trace : l'affichage n'est pas retenté s'il en est la cause.
 SKIP=0; LAST=
 if [ -f "$TRACE" ]; then
  while read LINE; do LAST=$LINE; done < "$TRACE"
  if [ "$LAST" = ECRAN ]; then SKIP=1; fi
  rm -f "$TRACE"
 fi
 echo "DEBUT $VERSION" > "$TRACE" || exit 80
 flush
 cp "$PAY/cfwtool" "$V" && chmod 755 "$V" && "$V" verify "$V" "$PAY/cfwtool" || { trace "ARRET 81 cfwtool"; exit 81; }
 [ -n "$LAST" ] && raw "controle precedent interrompu apres: $LAST"
 splash_start
 prog "30 LECTURE DU CIC / READING THE CIC"
 check_cfw
 check_hmi
 prog "50 FLASH, DISQUE / FLASH, HARD DISK"
 check_flash
 check_hdd
 prog "70 PLUGINS"
 check_ids
 check_screen
 if [ "$BAD" != 0 ]; then VFR="INCOMPATIBLE EN L'ETAT"; VEN="NOT COMPATIBLE AS IT IS"; SCR="NON COMPATIBLE / NOT COMPATIBLE"
 elif [ "$DOUBT" != 0 ]; then VFR="A CONFIRMER"; VEN="TO CONFIRM"; SCR="A CONFIRMER / TO CONFIRM"
 else VFR="COMPATIBLE"; VEN="COMPATIBLE"; SCR="COMPATIBLE"; fi

 prog "85 ECRITURE DU RAPPORT / WRITING THE REPORT"
 trace "RAPPORT"
 echo "$VERSION$CODES" > $T.fp || arret 82 "MEMOIRE / MEMORY"
 # Même résultat, déjà écrit en entier sur cette clé : pas de nouveau redémarrage.
 N=0; NEW=
 while [ "$N" -lt "$MAX" ]; do
  N=$((N + 1))
  NNN=$N
  while [ "${#NNN}" -lt 3 ]; do NNN=0$NNN; done
  if [ -f "$USB/RAPPORT-$NNN.TXT" ]; then
   if "$V" verify $T.fp "$PAY/R$NNN.ID" 2>/dev/null; then
    rm -f "$TRACE"
    prog "100 DEJA FAIT: RAPPORT $NNN / ALREADY DONE: REPORT $NNN"
    exit 0
   fi
  elif [ -z "$NEW" ]; then NEW=$NNN; fi
 done
 [ -n "$NEW" ] || arret 83 "$MAX RAPPORTS, VIDER LA CLE / $MAX REPORTS, EMPTY THE STICK"
 NNN=$NEW
 REP="$USB/RAPPORT-$NNN.TXT"
 rm -f "$PAY/R$NNN.ID" "$PAY/R$NNN.NEW"
 DAY=$(date 2>/dev/null)
 report > $T.rep || arret 82 "MEMOIRE / MEMORY"
 # L'identifiant d'abord : un redémarrage n'arrive jamais sans lui.
 if save $T.rep "$PAY/R$NNN.NEW" && save $T.fp "$PAY/R$NNN.ID" && mv -f "$PAY/R$NNN.NEW" "$REP" && rm -f "$TRACE" &&
  flush && "$V" verify $T.rep "$REP" && "$V" verify $T.fp "$PAY/R$NNN.ID"; then
  prog "100 $SCR - RAPPORT / REPORT $NNN OK"
  splash_end
  flush
  "$V" sysreboot || rm -f "$PAY/R$NNN.ID"   # refusé : la prochaine insertion réessaie
  exit 0
 fi
 rm -f "$PAY/R$NNN.NEW" "$PAY/R$NNN.ID" "$REP"
 arret 84 "RAPPORT NON ECRIT / REPORT NOT WRITTEN"
}
echo "CONTROLES / CHECKS" >&2
# Tout est lu avant de commencer : retirer la clé ne coupe pas le script au milieu.
trap finish EXIT
trap 'exit 129' HUP
trap 'exit 130' INT
trap 'exit 143' TERM
main
exit
