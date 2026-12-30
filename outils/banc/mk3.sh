set -e
CC=sh4-linux-gnu-gcc-14; F="-O2 -std=gnu99 -w -DLV_CONF_INCLUDE_SIMPLE -DLV_LVGL_H_INCLUDE_SIMPLE -isystem /tmp/sdk/include -I/tmp/w/lv"
mkdir -p o; find /tmp/w/lv/src -name '*.c' | xargs -P4 -I{} sh -c 'sh4-linux-gnu-gcc-14 '"$F"' -c {} -o o/$(echo {} | tr / _).o'
$CC $F -c host3.c -o h3.o
$CC -rdynamic h3.o $(ls o/*.o | grep -v o/host.o) -Wl,--no-as-needed -lm -ldl -lpthread -o host3
