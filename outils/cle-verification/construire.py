#!/usr/bin/env python3
"""Assemble le ZIP de la clé de vérification.

    python3 outils/cle-verification/construire.py CFW-0.12.0-usb.zip out/

Les deux programmes viennent de CFW 0.12.0 de josemalm32 (PolyForm Noncommercial 1.0.0). Ils ne sont pas dans
ce dépôt : le ZIP d'installation de CFW est lu, et leur empreinte vérifiée.
"""
import hashlib
import re
import sys
import zipfile
from pathlib import Path

ICI = Path(__file__).resolve().parent
VERSION = '1.0'
CFW = {
    'cfwtool': '7dd5f84e5022e0f37f7d6f0b4095039f5e541ad04171e676515a2f4076e65f9f',
    'cfwsplash': 'c40875829a28c37b566cf5b8af89f831fc85aeb5c3f9ad9314b5826b12bad537',
}


def coder(data: bytes) -> bytes:
    """Le codage que le CIC attend de copie_scr.sh, d'après tools/encdec_sh.py de CFW. Le refaire décode."""
    seed, out = 0x001BE3AC, bytearray()
    for byte in b'\0' + data:  # la première valeur du générateur n'est pas utilisée
        out.append(byte ^ (seed & 0xFF))
        r1 = ((seed >> 1) | (seed << 31)) & 0xFFFFFFFF
        r3 = (((r1 >> 16) & 0xFF) + r1) & 0xFFFFFFFF
        seed = (r3 - (((r3 >> 8) & 0xFF) << 16)) & 0xFFFFFFFF
    return bytes(out[1:])


def script() -> bytes:
    text = (ICI / 'copie_scr.plain.sh').read_text(encoding='utf-8')
    # Les commentaires restent dans le dépôt : le CIC ne reçoit que de l'ASCII.
    lines = [line for i, line in enumerate(text.split('\n')) if i == 0 or not line.lstrip().startswith('#')]
    lines = [re.sub(r'\s+# .*$', '', line) for line in lines]
    return '\n'.join(lines).replace('@VERSION@', VERSION).encode('ascii')


def fichiers(cfw_zip) -> dict:
    out = {'copie_scr.sh': coder(script())}
    lisez = (ICI / 'LISEZMOI.txt').read_text(encoding='ascii').replace('@VERSION@', VERSION)
    out['LISEZMOI.txt'] = lisez.replace('\n', '\r\n').encode('ascii')
    with zipfile.ZipFile(cfw_zip) as z:
        for name, digest in CFW.items():
            data = z.read('CFW/' + name)
            if hashlib.sha256(data).hexdigest() != digest:
                raise SystemExit(f'{name} : ce n\'est pas celui de CFW 0.12.0')
            out['VERIFICATION/' + name] = data
        out['VERIFICATION/LVGL-LICENCE.txt'] = z.read('CFW/LVGL-LICENCE.txt')
    sdk = ICI.parent / 'sdk'
    out['VERIFICATION/CFW-LICENCE.txt'] = (sdk / 'NOTICE.md').read_bytes() + b'\n\n' + (sdk / 'LICENSE.md').read_bytes()
    return out


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    dest = Path(sys.argv[2])
    dest.mkdir(parents=True, exist_ok=True)
    target = dest / f'CIC-Studio-verification-{VERSION}.zip'
    with zipfile.ZipFile(target, 'w', zipfile.ZIP_DEFLATED) as z:
        for name, data in sorted(fichiers(sys.argv[1]).items()):
            info = zipfile.ZipInfo(name, (2026, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o644 << 16
            z.writestr(info, data)
    print(target)


if __name__ == '__main__':
    main()
