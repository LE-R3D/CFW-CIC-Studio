import importlib.util
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
import zipfile

ROOT=Path(__file__).resolve().parents[1]

class BuildTests(unittest.TestCase):
    def test_profile_inventory(self):
        spec = importlib.util.spec_from_file_location('verify', ROOT/'tools/verify_package.py')
        verify = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(verify)
        files = verify.profile_files()
        self.assertEqual(set(files.values()), set((ROOT/'profiles').rglob('*.profile')))
        self.assertEqual(len(files), len(set(k.lower() for k in files)))
        self.assertEqual(files['MSV70.profile'], ROOT/'profiles/ef/MSV70.profile')
        self.assertIn('candidate-MSV70.profile', files)

    def test_battery_and_diesel_lambda_decode(self):
        """The reads of Live Monitor 0.9.7: every sample goes through the decoder of the app, and 14 V or lambda 2 fit in the reply."""
        found={36:0,27:0}
        with tempfile.TemporaryDirectory() as temp:
            exe=Path(temp)/'decode';copy=Path(temp)/'copy.profile'
            subprocess.run(['gcc','-std=c99','-Iinclude','src/core.c','src/profile.c','tests/ef_decode.c','-lm','-o',str(exe)],cwd=ROOT,check=True)
            for item in json.loads((ROOT/'profiles/ef/coverage.json').read_text(encoding='utf8')):
                text=(ROOT/'profiles/ef'/(item['ecu']+'.profile')).read_text(encoding='ascii') if item.get('signals') else ''
                for sig,usual in ((36,14),(27,2)):
                    s=item.get('signals',{}).get(str(sig))
                    if not s or (sig==27 and not {'12','13','14','15'}&set(item['signals'])):continue
                    self.assertIn(s['line'],text.splitlines(),item['ecu'])
                    f=s['line'].split();width,scale,offset=int(f[4]),float(f[7]),float(f[8])
                    raw=round((usual-offset)/scale);self.assertTrue(0<=raw<256**width,item['ecu'])
                    data=[(r,v*s['factor']) for r,v in s['samples']]+[(raw,raw*scale+offset)]
                    copy.write_text(text.replace('verified 1','verified 0'),encoding='ascii')
                    out=subprocess.run([str(exe),str(copy)],input=''.join(f'{sig} {r} {v:.17g}\n' for r,v in data),text=True,capture_output=True)
                    self.assertEqual(out.returncode,0,item['ecu']);self.assertTrue(int(out.stdout.split()[2])>>sig&1,item['ecu'])
                    found[sig]+=1
        self.assertEqual(found[36],84);self.assertEqual(found[27],26)

    def test_the_s2_profile_is_the_one_in_the_app(self):
        """Every request of S2 comes from a profile that travels in the package, and only reads."""
        spec=importlib.util.spec_from_file_location('s2_profile',ROOT/'tools/s2_profile.py')
        s2=importlib.util.module_from_spec(spec);spec.loader.exec_module(s2)
        self.assertEqual(s2.OUTPUT.read_text(encoding='ascii'),s2.generate())
        text=s2.PROFILE.read_text(encoding='ascii')
        for old,new in (('22DC12 62DC12','2EDC12 6EDC12'),('22F150 62F150 0F1480','1003 5003 0F1480'),('verified 1','verified 0'),
                        ('224002 624002 7','224002 624003 7'),('S2PROFILE 1','S2PROFILE 2')):
            with self.assertRaises(ValueError):
                fields=s2.parse(text.replace(old,new));self.fail(fields)
        self.assertEqual(s2.OUTPUT_E.read_text(encoding='ascii'),s2.generate_e())
        text=s2.PROFILE_E.read_text(encoding='ascii')
        for old,new in (('2109 6109','3109 7109'),('2101 6101','2120 6120'),('224003 624003','2E4003 6E4003'),('1A80 5A80','1081 5081'),
                        ('224002 624002 5','224002 624003 5'),('verified 1','verified 0'),('S2PROFILE 2','S2PROFILE 1')):
            self.assertIn(old,text)
            with self.assertRaises(ValueError):
                fields=s2.parse_e(text.replace(old,new));self.fail(fields)
        code=(ROOT/'src/s2_vehicle.h').read_text()
        self.assertNotIn('cfw_car_query',code)
        self.assertEqual(code.count('n57_session_query('),1)

    def test_messages_do_not_collide(self):
        """S2 has its own word in the protocol; X stays the lost sample of Live Monitor."""
        self.assertIn('"N57/1 DRV ',(ROOT/'src/s2_state.h').read_text())
        self.assertIn('"N57/1 DRV ',(ROOT/'src/s2_vehicle.h').read_text())
        for f in (ROOT/'src').glob('s2_*.h'):self.assertNotIn('"N57/1 X ',f.read_text())
        self.assertIn('N57/1 DRV ',(ROOT/'docs/architecture.md').read_text())

    def test_the_receipt_tells_the_car(self):
        """The car of the development and the last version driven in it, without anything that identifies the car itself."""
        text=(ROOT/'packaging/vehicle.json').read_text(encoding='utf8');car=json.loads(text)
        self.assertEqual(set(car),{'state','last_version_driven','development_vehicle'})
        self.assertRegex(car['last_version_driven'],r'^\d+\.\d+\.\d+$')
        self.assertNotRegex(text.upper(),r'VIN|WBA[A-Z0-9]{5}')

    def test_vehicle_entry(self):
        import configparser
        config = configparser.ConfigParser(interpolation=None)
        config.read(ROOT/'packaging/plugin.ini', encoding='utf8')
        plugin = config['plugin']
        self.assertEqual(plugin['id'], 'cic-studio-s2')
        self.assertEqual(plugin['menu'], 'VehicleInformation')
        self.assertEqual(plugin['type'], 'app')
        self.assertNotIn('lib', plugin)
        self.assertEqual(plugin['autostart'], '0')
        lock = json.loads((ROOT/'dependencies.lock.json').read_text())
        self.assertEqual(plugin.getint('min_framework'), lock['cfw']['framework_abi'])
        self.assertIn('#define N57_VERSION "' + plugin['version'] + '"',
                      (ROOT/'include/n57/core.h').read_text(encoding='utf8'))

    def test_diagnosis_client_is_the_pinned_copy(self):
        lock = json.loads((ROOT/'dependencies.lock.json').read_text())
        base = ROOT/'third_party/cfw-diag'
        found = {p.relative_to(base).as_posix(): hashlib.sha256(p.read_bytes().replace(b'\r\n', b'\n')).hexdigest()
                 for p in base.rglob('*') if p.is_file() and p.name != 'SOURCE.txt'}
        self.assertEqual(found, lock['cfw']['diagnosis_client'])
        self.assertIn(lock['cfw']['revision'], (base/'SOURCE.txt').read_text())

    def test_self_consistent_but_unpinned_headers_are_rejected(self):
        spec=importlib.util.spec_from_file_location('n57_build',ROOT/'tools/build.py')
        build=importlib.util.module_from_spec(spec);spec.loader.exec_module(build)
        with tempfile.TemporaryDirectory() as t:
            sdk=Path(t);files={}
            for name in ('cicfw/app.h','cicfw/gfx.h','cicfw/lvgl.h',
                         'cicfw/lvgl_config.h','lvgl/lvgl.h','lv_conf.h'):
                path=sdk/'include'/name;path.parent.mkdir(parents=True,exist_ok=True)
                path.write_bytes(b'changed');files['include/'+name]=hashlib.sha256(b'changed').hexdigest()
            manifest=dict(files=files,revision=build.LOCK['cfw']['revision'],dirty_headers=False,
                          contract=build.LOCK['lvgl']['contract'],soname=build.LOCK['lvgl']['soname'])
            (sdk/'lvgl-sdk.json').write_text(json.dumps(manifest))
            with self.assertRaisesRegex(ValueError,'Unpinned SDK headers'):
                build.sdk_check(sdk)
            with self.assertRaisesRegex(ValueError,'library missing'):
                build.sdk_check(sdk,dev=True,platform='linux')

    def test_sdk_rejects_file_omitted_from_manifest(self):
        spec=importlib.util.spec_from_file_location('n57_build',ROOT/'tools/build.py')
        build=importlib.util.module_from_spec(spec);spec.loader.exec_module(build)
        with tempfile.TemporaryDirectory() as t:
            sdk=Path(t);(sdk/'include').mkdir()
            (sdk/'include/untracked.h').write_bytes(b'changed')
            (sdk/'lvgl-sdk.json').write_text(json.dumps({'files':{}}))
            with self.assertRaisesRegex(ValueError,'inventory'):
                build.sdk_check(sdk,dev=True)

    def test_reference_revision_matches_dependency_lock(self):
        spec=importlib.util.spec_from_file_location('reference_prepare',ROOT/'tools/prepare_reference.py')
        prepare=importlib.util.module_from_spec(spec);spec.loader.exec_module(prepare)
        lock=json.loads((ROOT/'dependencies.lock.json').read_text())
        self.assertEqual(prepare.REVISION,lock['ediabaslib_reference']['revision'])

    def test_incomplete_package_is_rejected(self):
        spec=importlib.util.spec_from_file_location('n57_verify',ROOT/'tools/verify_package.py')
        verify=importlib.util.module_from_spec(spec);spec.loader.exec_module(verify)
        with tempfile.TemporaryDirectory() as t:
            path=Path(t)/'bad.zip'
            with zipfile.ZipFile(path,'w') as z:z.writestr('plugins/cic-studio-s2/plugin.ini','[plugin]\nid=cic-studio-s2\n')
            with self.assertRaises(ValueError):verify.verify_package(path)

    def test_sdk_hash_is_enforced(self):
        spec=importlib.util.spec_from_file_location('n57_build',ROOT/'tools/build.py')
        build=importlib.util.module_from_spec(spec);spec.loader.exec_module(build)
        with tempfile.TemporaryDirectory() as t:
            sdk=Path(t);(sdk/'include/cicfw').mkdir(parents=True)
            (sdk/'include/cicfw/module.h').write_bytes(b'changed')
            (sdk/'lvgl-sdk.json').write_text(json.dumps({'files':{
                'include/cicfw/module.h':'0'*64}}))
            with self.assertRaisesRegex(ValueError,'hash'):
                build.sdk_check(sdk,dev=True)

    def test_release_inventory_and_link_policy(self):
        import struct
        spec=importlib.util.spec_from_file_location('verify',ROOT/'tools/verify_package.py')
        verify=importlib.util.module_from_spec(spec);spec.loader.exec_module(verify)
        self.assertEqual(verify.BINARIES,{'app.so'})
        self.assertNotIn('n57-d73-ident.profile',verify.REQUIRED)
        self.assertIn('LVGL-LICENCE.txt',verify.REQUIRED)
        # Minimal dynamic section with one DT_NEEDED entry.
        image=bytearray(256)
        struct.pack_into('<I',image,32,64)
        struct.pack_into('<HHH',image,46,40,2,0)
        struct.pack_into('<10I',image,64,0,6,0,0,144,8,1,0,0,0)
        struct.pack_into('<10I',image,104,0,3,0,0,152,104,0,0,0,0)
        struct.pack_into('<II',image,144,1,0)
        image[152:]=b'libc.so.2'+bytes(1)
        self.assertEqual(verify.needed_libraries(image),['libc.so.2'])
        image[144]=0
        self.assertEqual(verify.needed_libraries(image),[])

    def test_the_app_is_every_source_of_the_plugin(self):
        spec=importlib.util.spec_from_file_location('n57_build',ROOT/'tools/build.py')
        build=importlib.util.module_from_spec(spec);spec.loader.exec_module(build)
        self.assertEqual(sorted(build.SOURCES),sorted(p.stem for p in (ROOT/'src').glob('*.c')))

if __name__=='__main__':unittest.main()
