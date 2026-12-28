#!/bin/sh
# Compile the actual runtime bridge with minimal host File Manager doubles.
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
output=${1:?usage: sh libretro/tests/open.sh OUTPUT [SYSCALLS_SOURCE]}
source=${2:-"$root/libretro/syscalls.c"}
mkdir -p "$output"
for carbon in 0 1; do
 for tls in 0 1; do
  option=
  if [ "$tls" = 1 ]; then option=-DTEST_THREAD_ERRNO; fi
  "${CC:-cc}" -std=gnu11 -Wall -Wextra -Werror -Wno-trigraphs -Wno-multichar -Wno-pointer-sign \
   -Wno-unused-parameter -Wno-unused-but-set-variable -Wno-c23-extensions \
   -D_exit=retro68_test_exit \
   -Dcreat=retro68_test_creat -DTARGET_API_MAC_CARBON=$carbon $option \
   -I"$root/libretro/tests/include" "$source" "$root/libretro/tests/open.c" \
   -o "$output/open-$carbon-$tls"
  "$output/open-$carbon-$tls"
 done
done
