"""Lance le vrai script de la clé sur un faux CIC : dossiers de l'ordinateur, programmes de CFW imités.
Ce n'est pas un essai dans une voiture. CFWTOOL=<cfwtool compilé pour l'ordinateur> remplace l'imitation."""
import os
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

import construire

KSH = os.environ.get('KSH') or shutil.which('mksh') or shutil.which('ksh') or shutil.which('sh')
OUTIL = r'''#!/bin/sh
case "$1" in
 verify) [ -f "$BENCH/verify_bad" ] && case "$3" in */RAPPORT-*) exit 1;; esac; cmp -s "$2" "$3";;
 hmibuild) read B < "$2"; case "$B" in B*) echo "${B%% *}";; *) echo illisible >&2; exit 1;; esac;;
 connector) [ -f "$BENCH/ids" ] && while read L; do echo "$L"; done < "$BENCH/ids"
  echo 0 > "$2"; [ ! -f "$BENCH/ids_full" ];;
 sysreboot) echo reboot >> "$BENCH/reboots"; [ ! -f "$BENCH/reboot_fail" ];;
 *) exit 2;;
esac
'''
VRAI = r'''#!/bin/sh
case "$1" in sysreboot|connector) exec "$BENCH/imite" "$@";; esac
exec "%s" "$@"
'''
ECRAN = r'''#!/bin/sh
if [ "$1" = --restore ]; then rm -f "$2"; exit 0; fi
if [ -f "$BENCH/ecran_ko" ]; then echo "lmgr init failed" >&2; exit 1; fi
echo x > "$4"; echo "CIC display 1280x480 format=1; cid=301" >&2
last=; i=0
while [ $i -lt 400 ]; do i=$((i+1))
 l=; read l < "$2"
 [ -n "$l" ] && [ "$l" != "$last" ] && { echo "$l" >> "$BENCH/ecran"; last=$l; }
 case "$l" in 100*|ERR*) rm -f "$4"; exit 0;; esac
 /bin/sleep 0.02
done
'''
DF = '''#!/bin/sh
case "$2" in */EFS_RO) [ -f "$BENCH/df_ko" ] && exit 1; F=${FLASH:-120}; U=9000;; *) F=${DISQUE:-30000}; U=130000;; esac
echo "Filesystem 1K-blocks Used Available Use% Mounted"
echo "/dev/x 999999 $U $F 90% $2"
'''

CP = '''#!/bin/sh
case "$2" in *.NEW) [ -f "$BENCH/pleine" ] && { echo debut > "$2"; echo "No space left" >&2; exit 1; };; esac
exec /bin/cp "$@"
'''


class Cle(unittest.TestCase):
    def setUp(self):
        self.t = Path(tempfile.mkdtemp(prefix='cle-'))
        self.addCleanup(shutil.rmtree, self.t, True)
        self.usb, self.cic, self.bench, self.ram = (self.t / n for n in ('usb', 'cic', 'bench', 'ram'))
        for d in (self.usb / 'VERIFICATION', self.bench / 'bin', self.ram, self.cic / 'hbuser',
                  self.cic / 'EFS_RO/Hmi/data/ro/Plugins/CarPlay', self.cic / 'EFS_RO/DSP/DM642', self.cic / 'hbdebug'):
            d.mkdir(parents=True)
        (self.cic / 'EFS_RO/DSP/DM642/dvd_dm642.bin').write_bytes(b'0' * 2363004)
        (self.cic / 'HmiMain').write_text('illisible\n')
        pay = self.usb / 'VERIFICATION'
        (self.bench / 'imite').write_text(OUTIL)
        (self.bench / 'imite').chmod(0o755)
        vrai = os.environ.get('CFWTOOL')
        (pay / 'cfwtool').write_text(VRAI % vrai if vrai else OUTIL)
        (pay / 'cfwsplash').write_text(ECRAN)
        for name, text in (('df', DF), ('sleep', '#!/bin/sh\nexec /bin/sleep 0.1\n'), ('sync', '#!/bin/sh\n'), ('cp', CP)):
            (self.bench / 'bin' / name).write_text(text)
            (self.bench / 'bin' / name).chmod(0o755)
        text = construire.script().decode()
        for old, new in (('PATH=/bin:', f'PATH={self.bench}/bin:/bin:'), ('EFS=/mnt/EFS_RO\n', f'EFS={self.cic}/EFS_RO\n'),
                         ('HDD=/mnt/hbdebug\n', f'HDD={self.cic}/hbdebug\n'), ('HBUSER=/mnt/hbuser\n', f'HBUSER={self.cic}/hbuser\n'),
                         ('HMI=/usr/Hmi/bin/HmiMain\n', f'HMI={self.cic}/HmiMain\n'), ('T=/tmp/cicverif\n', f'T={self.ram}/cv\n')):
            self.assertEqual(text.count(old), 1, old)
            text = text.replace(old, new)
        text = re.sub(r'\nUSBS="[^"]*"', '\nUSBS=""', text)
        (self.usb / 'copie_scr.sh').write_text(text)

    def etat(self):
        return {str(p): (p.lstat().st_mtime_ns, p.lstat().st_mode, p.read_bytes() if p.is_file() else b'')
                for p in sorted(self.cic.rglob('*'))}

    def lance(self, code=0, propre=True, **env):
        avant = self.etat()
        p = subprocess.run([KSH, str(self.usb / 'copie_scr.sh')], env={**os.environ, 'BENCH': str(self.bench), **env},
                           capture_output=True, text=True, timeout=30)
        self.assertEqual(p.returncode, code, p.stdout + p.stderr)
        self.assertEqual(p.stdout + p.stderr, '')
        if propre:
            self.assertEqual((self.usb / 'VERIFICATION/JOURNAL.TXT').read_text().splitlines()[1:], ['CONTROLES / CHECKS'])
        self.assertEqual(self.etat(), avant, 'le CIC a changé')
        self.assertEqual(list(self.ram.iterdir()), [], 'restes en mémoire')

    def rapport(self, n=1):
        text = (self.usb / f'RAPPORT-{n:03}.TXT').read_bytes().decode('ascii')
        self.assertTrue(text.endswith('FIN DU RAPPORT / END OF REPORT\n'))
        return text

    def lignes(self, name):
        p = self.bench / name
        return p.read_text().splitlines() if p.exists() else []

    def rapports(self):
        return sorted(p.name for p in self.usb.glob('RAPPORT*'))

    def cfw(self, version='0.12.0', studio='0.9.20'):
        d = self.cic / 'hbdebug/cicfw'
        (d / 'logs').mkdir(parents=True)
        (d / 'apps/cic-studio-s2').mkdir(parents=True)
        (d / 'runtime.so').write_text('x')
        (d / 'logs/framework.log').write_text(f'100 attach CFW 0.11.0\n200 autre\n300 attach CFW {version}\n')
        if studio:
            (d / 'apps/cic-studio-s2/active').write_text(studio + '\n')
        (self.cic / 'EFS_RO/Hmi/data/ro/Plugins/CFW').mkdir()
        (self.cic / 'EFS_RO/Hmi/data/ro/Plugins/CFW/CFW.so').write_text('x')

    def test_compatible_puis_pas_de_boucle(self):
        (self.bench / 'ids').write_text('PLUGIN_ID 137 CarPlay\n')
        self.lance()
        r = self.rapport()
        self.assertIn('RESULTAT : COMPATIBLE\n', r)
        self.assertIn('RESULT: COMPATIBLE\n', r)
        for text in ('120 Kio libres', '30000 Kio libres', '1280x480', 'REMOTE_HMI', 'PLUGIN_ID 137 CarPlay', "CFW n'est pas installe"):
            self.assertIn(text, r)
        self.assertEqual(self.lignes('reboots'), ['reboot'])
        self.assertEqual(self.lignes('ecran')[-1], '100 COMPATIBLE - RAPPORT / REPORT 001 OK')
        self.assertFalse((self.usb / 'VERIFICATION/EN-COURS.TXT').exists())
        self.lance(DISQUE='29000')  # la place du disque bouge toute seule : même résultat
        self.assertEqual(self.lignes('reboots'), ['reboot'])
        self.assertEqual(self.rapports(), ['RAPPORT-001.TXT'])
        self.assertIn('DEJA FAIT', self.lignes('ecran')[-1])
        (self.usb / 'RAPPORT-001.TXT').unlink()  # effacé : le contrôle recommence
        self.lance()
        self.assertEqual(len(self.lignes('reboots')), 2)
        self.lance(FLASH='200')  # une autre voiture
        self.assertEqual(len(self.lignes('reboots')), 3)
        self.assertEqual(self.rapports(), ['RAPPORT-001.TXT', 'RAPPORT-002.TXT'])

    def test_incompatible(self):
        for name, prepare, env, attendu in (
            ('flash', lambda: 0, {'FLASH': '63'}, 'Flash : 63 Kio libres seulement'),
            ('disque', lambda: 0, {'DISQUE': '4095'}, 'Disque dur : 4095 Kio libres seulement'),
            ('ids', lambda: (self.bench / 'ids_full').write_text('') or (self.bench / 'ids').write_text('CONNECTOR_NO_FREE_RANGE\n'), {},
             'pas 17 numeros'),
            ('plugins', lambda: shutil.rmtree(self.cic / 'EFS_RO/Hmi'), {}, 'dossier des plugins BMW'),
            ('hdd', lambda: shutil.rmtree(self.cic / 'hbdebug'), {}, "s'installe n'existe pas"),
        ):
            with self.subTest(name):
                self.doCleanups()
                self.setUp()
                prepare()
                self.lance(**env)
                tete = self.rapport().split('DETAIL')[0]
                self.assertIn("RESULTAT : INCOMPATIBLE EN L'ETAT", tete)
                self.assertIn(attendu, tete)
                self.assertEqual(self.lignes('reboots'), ['reboot'])

    def test_a_confirmer(self):
        for name, prepare, attendu in (
            ('ecran', lambda: (self.bench / 'ecran_ko').write_text(''), "L'essai d'affichage"),
            ('df', lambda: (self.bench / 'df_ko').write_text(''), 'flash : illisible'),
            ('version', lambda: (self.cic / 'EFS_RO/DSP/DM642/dvd_dm642.bin').unlink(), 'CFW 0.12.3'),
            ('sans HmiMain', lambda: ((self.cic / 'HmiMain').unlink(), (self.cic / 'EFS_RO/DSP/DM642/dvd_dm642.bin').unlink()), 'ne se lit pas'),
            ('ancien', lambda: (self.cic / 'HmiMain').write_text('B0808-500-0920E Build x\n'), 'plus ancienne'),
            ('coupe', lambda: (self.usb / 'VERIFICATION/EN-COURS.TXT').write_text('DEBUT\nECRAN\n'), 'Affichage non essaye'),
        ):
            with self.subTest(name):
                self.doCleanups()
                self.setUp()
                prepare()
                self.lance()
                tete = self.rapport().split('DETAIL')[0]
                self.assertIn('RESULTAT : A CONFIRMER', tete)
                self.assertIn(attendu, tete)

    def test_versions(self):
        for build in ('B0909-500-0920E', 'B1112-500-1130E'):
            with self.subTest(build):
                self.doCleanups()
                self.setUp()
                (self.cic / 'HmiMain').write_text(build + ' Build x\n')
                self.lance()
                self.assertIn('RESULTAT : COMPATIBLE', self.rapport())
                self.assertIn(f'version {build}', self.rapport())

    def test_deja_installe(self):
        self.cfw()
        self.lance(FLASH='10', DISQUE='100')
        r = self.rapport()
        self.assertIn('RESULTAT : A CONFIRMER', r)
        self.assertIn('(version 0.12.0)', r)
        self.assertIn('CIC Studio est deja installe (version 0.9.20)', r)
        self.assertNotIn("mettre CFW a jour d'abord", r)

    def test_535d(self):
        # Rapport de la 535d F11 du 2026-12-30 : pas de HmiMain visible, pas de journal, et CFW 0.12.0 qui marche.
        self.cfw()
        (self.cic / 'HmiMain').unlink()
        (self.cic / 'EFS_RO/DSP/DM642/dvd_dm642.bin').unlink()
        (self.cic / 'hbdebug/cicfw/logs/framework.log').unlink()
        (self.cic / 'hbdebug/cicfw/runtime.so').write_bytes(b'0' * 64316)
        (self.bench / 'ids').write_text('PLUGIN_ID 5 PIM\nPLUGIN_ID 124 A4AApp\nPLUGIN_ID 0 AAP\nPLUGIN_ID 0 CAP\n')
        self.lance(FLASH='303', DISQUE='128224')
        r = self.rapport()
        self.assertIn('RESULTAT : COMPATIBLE\n', r)
        self.assertIn('CFW est deja installe (version 0.12.0)', r)
        self.assertIn('HmiMain non visible', r)
        self.assertEqual(self.lignes('reboots'), ['reboot'])

    def test_cfw_ancien(self):
        self.cfw('0.11.6', None)
        self.lance()
        self.assertIn("mettre CFW a jour d'abord", self.rapport())

    def test_rapport_mal_relu_pas_de_redemarrage(self):
        if os.environ.get('CFWTOOL'):
            self.skipTest('panne de l\'imitation')
        (self.bench / 'verify_bad').write_text('')
        self.lance(code=84)
        self.assertEqual(self.lignes('reboots'), [])
        self.assertEqual(self.rapports(), [])
        self.assertEqual(self.lignes('ecran')[-1], 'ERR RAPPORT NON ECRIT / REPORT NOT WRITTEN')
        self.assertIn('ARRET 84', (self.usb / 'VERIFICATION/EN-COURS.TXT').read_text())
        (self.bench / 'verify_bad').unlink()
        self.lance()
        self.assertEqual(self.lignes('reboots'), ['reboot'])

    def test_cle_pleine(self):
        (self.bench / 'pleine').write_text('')
        self.lance(code=84)
        self.assertEqual(self.lignes('reboots'), [])
        self.assertEqual(sorted(p.name for p in self.usb.rglob('*') if p.is_file()),
                         ['EN-COURS.TXT', 'JOURNAL.TXT', 'cfwsplash', 'cfwtool', 'copie_scr.sh'])

    def test_redemarrage_refuse_reessaye(self):
        (self.bench / 'reboot_fail').write_text('')
        self.lance()
        (self.bench / 'reboot_fail').unlink()
        self.lance()
        self.assertEqual(len(self.lignes('reboots')), 2)
        self.lance()
        self.assertEqual(len(self.lignes('reboots')), 2)

    def test_nombre_de_redemarrages_limite(self):
        for n in range(1, 21):
            (self.usb / f'RAPPORT-{n:03}.TXT').write_text('x')
        self.lance(code=83)
        self.assertEqual(self.lignes('reboots'), [])

    def test_outil_abime(self):
        (self.usb / 'VERIFICATION/cfwtool').write_text('#!/bin/sh\nexit 1\n')
        self.lance(code=81)
        self.assertEqual(self.rapports(), [])

    def test_script_refuse_laisse_une_trace(self):
        p = self.usb / 'copie_scr.sh'
        p.write_text(p.read_text().replace('\nmain() {', '\nmain() { fi', 1))
        self.lance(code=1, propre=False)
        self.assertIn('syntax error', (self.usb / 'VERIFICATION/JOURNAL.TXT').read_text())
        self.assertEqual(self.lignes('reboots'), [])

    def test_script(self):
        text = construire.script().decode('ascii')
        self.assertEqual(construire.coder(construire.coder(text.encode())), text.encode())
        self.assertNotIn('@', text)
        self.assertFalse(re.search(r'\\(?!\n)', text), 'echo du ksh interprète la barre oblique inverse')
        self.assertFalse(re.search(r'\$\([^()]*\bcase\b', text))
        for mot in ('mount', 'mkdir', 'sed', 'cat', 'printf', 'grep', 'awk', 'touch', 'slay', 'dd', 'moip'):
            self.assertFalse(re.search(rf'(^|[;&|(]|\bthen|\bdo)\s*{mot}\b', text, re.M), mot)
        self.assertFalse(re.search(r'>>\s*"?\$(T|PROG|SERR|OWN)\b', text), 'pas d\'ajout dans /dev/shmem')
        # Voiture, 2026-12-30 : « stop() » est refusé par le ksh du CIC, où stop est un alias. Rien ne s'est lancé.
        alias = {'autoload', 'functions', 'hash', 'history', 'integer', 'local', 'login', 'newgrp', 'nohup', 'r', 'stop', 'suspend', 'type'}
        self.assertFalse(alias & set(re.findall(r'(?m)^(\w+)\(\)', text)))
        # Écritures : seulement sur la clé et en mémoire vive.
        for cible in re.findall(r'(?<![<0-9&])[0-9]?>>?\s*([^\s;)]+)', text):
            self.assertRegex(cible.strip('"'), r'^(/dev/null|&[12]|\$(T\.|PROG|TRACE|SERR|JOURNAL))', cible)
        for ligne in re.findall(r'\b(?:cp|mv|rm|chmod)\b[^;&|]*', text):
            self.assertFalse(re.search(r'\$(EFS|HDD|HBUSER|HMI|PLUG|CFW)\b|/mnt', ligne), ligne)
        # L'écran de CFW coupe après 63 signes.
        for ligne in re.findall(r'(?:prog|stop \d+) "(?:\d+ )?([^"]*)"', text):
            ligne = ligne.replace('$SCR', 'NON COMPATIBLE / NOT COMPATIBLE').replace('$NNN', '001').replace('$MAX', '20')
            self.assertLess(len(ligne), 64, ligne)


if __name__ == '__main__':
    unittest.main()
