#!/usr/bin/env bash
# Run from the Live Monitor tree after applying the S2 overlay.
# CFW_SDK points to the pinned, extracted CFW SDK.
set -euo pipefail
SH4="${1:-}" # the loops below use the arguments
SDK="${CFW_SDK:?Set CFW_SDK}"
export PYTHONDONTWRITEBYTECODE=1
mkdir -p out/host out/preview
gcc -std=gnu99 -Os -Wall -Wextra -Werror -DLV_CONF_INCLUDE_SIMPLE -Iinclude -isystem "$SDK/include" src/ui.c src/core.c src/screens.c src/profile.c tests/studio_test.c tests/fake_cfw.c "$SDK/lib/linux/libcicfw-lvgl8.so.1" -Wl,-rpath,"$SDK/lib/linux" -lm -lpthread -o out/host/studio
gcc -std=gnu99 -Wall -Wextra -Werror -O2 tests/performance_host.c -lm -o out/host/test_perf
out/host/test_perf
sed '/^#CIC1 /d' tests/faces.txt >out/host/plain.txt 
sed '/^#CIC1 /d' tests/f11-s1.txt >out/host/plain535.txt
sed '/^#CIC1 /d' tests/duo-s1.txt >out/host/duo.txt
for w in 800 1280; do
  out/host/studio "$w" tests/faces.txt face 300
  out/host/studio "$w" out/host/duo.txt raw 300
  out/host/studio "$w" tests/f11-s1.txt f11 0
  out/host/studio "$w" tests/faces.txt face nav
  out/host/studio "$w" out/host/plain.txt plain nav
  out/host/studio "$w" tests/f11-s1.txt f11 nav
  out/host/studio "$w" out/host/plain535.txt plain535 nav
  out/host/studio "$w" tests/studio.txt studio nav
done
gcc -std=gnu99 -Wall -Wextra -Werror -Iinclude -DN57_PRODUCTION -isystem "$SDK/include" tests/drive_host.c src/car.c src/transport.c src/profile.c src/core.c -lm -o out/host/drive_host
out/host/drive_host
gcc -std=gnu99 -Wall -Wextra -Werror -Iinclude -isystem "$SDK/include" tests/format_s2.c src/screens.c -o out/host/format_s2
out/host/format_s2
for w in 800 1280;do 
 out/host/studio "$w" tests/s2-sport.txt s2sport nav
 for k in m altitude;do
  S2_REBUILD=1 out/host/studio "$w" "tests/s2-$k.txt" "$k-base" nav
  out/host/studio "$w" "tests/s2-$k.txt" "$k-delta" nav
  S2_REBUILD=1 out/host/studio "$w" "tests/s2-$k.txt" "$k-base" 0
  out/host/studio "$w" "tests/s2-$k.txt" "$k-delta" 0
  for i in {0..7};do cmp out/preview/$k-base-$w-$i.ppm out/preview/$k-delta-$w-$i.ppm;done
 done
done
# Themes: every page by day and by night. nav also compares each partial switch with a full repaint, pixel by pixel.
for w in 800 1280;do
 for k in theme-carbone theme-horizon theme-nuit s3-carbone-m s3-horizon-m s3-nuit-m msport-bleu msport-ambre chart-axis curves names shapes shapes-bars shapes-studio shapes-bars-studio;do
  out/host/studio "$w" "tests/$k.txt" "$k" 60
  out/host/studio "$w" "tests/$k.txt" "$k" nav
 done
 S2_NIGHT=1 out/host/studio "$w" tests/theme-carbone.txt night 60
 S2_NIGHT=1 out/host/studio "$w" tests/s3-carbone-m.txt night nav
 for l in {0..7};do S2_LANGUAGE=$l out/host/studio "$w" tests/theme-carbone.txt "lang$l-theme" 0;done
done
gcc -std=gnu99 -Wall -Wextra -Werror -Iinclude -DN57_PRODUCTION -isystem "$SDK/include" tests/test_retry.c src/collector.c src/link.c src/car.c src/transport.c src/profile.c src/core.c src/control.c src/place.c src/storage.c src/screens.c -lm -o out/host/test_retry
# What the needles live from: new values reach the view at once and regularly, and the needle goes evenly between them.
gcc -std=gnu99 -Wall -Wextra -Werror -Iinclude -DN57_PRODUCTION -isystem "$SDK/include" tests/test_fresh.c src/collector.c src/link.c src/car.c src/transport.c src/profile.c src/core.c src/control.c src/place.c src/storage.c src/screens.c -lm -o out/host/test_fresh
out/host/test_fresh
QUICK=1 out/host/test_fresh
# Another screen is in front: no request to the car, and values at once afterwards.
gcc -std=gnu99 -Wall -Wextra -Werror -Iinclude -DN57_PRODUCTION -isystem "$SDK/include" tests/test_away.c src/collector.c src/link.c src/car.c src/transport.c src/profile.c src/core.c src/control.c src/place.c src/storage.c src/screens.c -lm -o out/host/test_away
out/host/test_away
# Battery and diesel lambda: from the ECU to the view, and the load of each page.
gcc -std=gnu99 -Wall -Wextra -Werror -Iinclude -DN57_PRODUCTION -isystem "$SDK/include" tests/test_battery.c src/collector.c src/link.c src/car.c src/transport.c src/profile.c src/core.c src/control.c src/place.c src/storage.c src/screens.c -lm -o out/host/test_battery
out/host/test_battery
gcc -std=gnu99 -Os -Wall -Wextra -Werror -DLV_CONF_INCLUDE_SIMPLE -Iinclude -Isrc -isystem "$SDK/include" tests/test_glide.c src/core.c src/screens.c src/profile.c tests/fake_cfw.c "$SDK/lib/linux/libcicfw-lvgl8.so.1" -Wl,-rpath,"$SDK/lib/linux" -lm -lpthread -o out/host/test_glide
out/host/test_glide
gcc -std=gnu99 -Os -Wall -Wextra -Werror -DLV_CONF_INCLUDE_SIMPLE -Iinclude -Isrc -isystem "$SDK/include" tests/test_languages.c src/core.c src/screens.c src/profile.c tests/fake_cfw.c "$SDK/lib/linux/libcicfw-lvgl8.so.1" -Wl,-rpath,"$SDK/lib/linux" -lm -lpthread -o out/host/test_languages
for w in 800 1280;do out/host/test_languages "$w" tests/theme-carbone.txt;done
gcc -std=gnu99 -Os -Wall -Wextra -Werror -DLV_CONF_INCLUDE_SIMPLE -Iinclude -Isrc -isystem "$SDK/include" tests/test_rev.c src/core.c src/screens.c src/profile.c tests/fake_cfw.c "$SDK/lib/linux/libcicfw-lvgl8.so.1" -Wl,-rpath,"$SDK/lib/linux" -lm -lpthread -o out/host/test_rev
out/host/test_rev
out/host/test_retry
# Every other language: every page of the panels is drawn and stays opaque.
for l in 0 1 3 4 5 6 7;do for w in 800 1280;do
 S2_LANGUAGE=$l out/host/studio "$w" tests/s2-m.txt "lang$l" 0
 S2_LANGUAGE=$l out/host/studio "$w" tests/studio.txt "lang$l-styles" 0
done;done
echo '32 full and differential cockpit frames identical'
# A host without the drawing calls of include/n57/host.h: the same pages, of widgets.
gcc -std=gnu99 -Os -Wall -Wextra -Werror -DN57_PLAIN -DLV_CONF_INCLUDE_SIMPLE -Iinclude -isystem "$SDK/include" src/ui.c src/core.c src/screens.c src/profile.c tests/studio_test.c tests/fake_cfw.c "$SDK/lib/linux/libcicfw-lvgl8.so.1" -Wl,-rpath,"$SDK/lib/linux" -lm -lpthread -o out/host/studio_plain
for w in 800 1280;do for k in msport-bleu msport-ambre chart-axis curves s3-carbone-m theme-carbone theme-nuit s2-m studio shapes shapes-bars shapes-bars-studio;do out/host/studio_plain "$w" "tests/$k.txt" "plain-$k" 60;done;done
# The driveline byte of the theme: both drives, the three engines, with and without the front axle values.
for d in 10 12 14 15 16 18;do
 sed "2s/^\\(#L3T .\{12\}\\)01/\\1$d/" tests/theme-carbone.txt >"out/host/drive-$d.txt"
 grep -q "^#L3T .\{12\}$d" "out/host/drive-$d.txt"
 out/host/studio 1280 "out/host/drive-$d.txt" "drive-$d" 60;out/host/studio_plain 1280 "out/host/drive-$d.txt" "plain-drive-$d" 60
done

# The rev bar blinks from its red zone on, and only the bar: themes, #CIC1 styles, widgets and the Driving page of the app.
for p in "" "-DN57_PLAIN";do
 gcc -std=gnu99 -Os -Wall -Wextra -Werror $p -DLV_CONF_INCLUDE_SIMPLE -Iinclude -isystem "$SDK/include" src/ui.c src/core.c src/screens.c src/profile.c tests/test_blink.c tests/fake_cfw.c "$SDK/lib/linux/libcicfw-lvgl8.so.1" -Wl,-rpath,"$SDK/lib/linux" -lm -lpthread -o out/host/blink
 for w in 800 1280;do
  for x in "msport-bleu 0 4386" "msport-bleu 1 4300" "msport-ambre 0 4386" "f11-s1 1 4250" "names 0 4300";do set -- $x;out/host/blink "$w" "tests/$1.txt" "$2" "$3";done
  [ -n "$p" ] || { out/host/blink "$w" tests/msport-bleu.txt 99 4250;out/host/blink "$w" tests/shapes-bars-studio.txt 0 4250; }
 done
done

python3 tools/s2_profile.py --check
python3 tools/build_web.py --check
PYTHONPATH=tests python3 -m unittest test_host test_screens test_build test_web
python3 tools/build.py --host-test
if [[ "$SH4" == "--sh4" ]]; then
  python3 tools/build.py
  python3 tools/verify_package.py out/cic-studio-s2-0.9.22-cfw.zip
  # Outside of the calls that Live Monitor also makes, only memory may be a strong import.
  if command -v readelf >/dev/null;then
    readelf --dyn-syms -W out/release/plugins/cic-studio-s2/app.so | awk '$7=="UND" && $5=="GLOBAL"{print $8}' | sort >out/host/imports.txt
    extra=$(LC_ALL=C comm -13 <(LC_ALL=C sort tests/imports.txt) <(LC_ALL=C sort out/host/imports.txt));[ -z "$extra" ] || { echo "New strong imports: $extra";exit 1; }
    echo "Imports: $(wc -l <out/host/imports.txt), all known to a host of widgets"
  fi
fi
