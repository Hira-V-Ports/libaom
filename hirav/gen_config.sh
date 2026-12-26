#!/bin/sh
# hirav/gen_config.sh -- what libaom's CMake writes for Hira-V's configuration, written into hirav/ (README.hira-v.md):
# hirav/config-generic/config/ (the C code alone: the Tang, the RV64 floor, the host's tests) and hirav/config-rvv/config/
# (the K3 and the Blackhole: libaom's RVV intrinsics), each with aom_config.h, aom_config.c, aom_version.h and the
# run-time-CPU-dispatch headers (static: CONFIG_RUNTIME_CPU_DETECT 0) -- each folder is the -I that "config/..." is
# found in; and hirav/sources.mk, the library's sources from CMake's compile_commands.json. Run from the repository's top with cmake, perl and the RV64 GCC (RV64_GCC).
#
# THE CONFIGURATION: the encoder alone (CONFIG_AV1_DECODER 0), 8 bits (CONFIG_AV1_HIGHBITDEPTH 0), good quality,
# real time and all-intra (not CONFIG_REALTIME_ONLY: AVIF stills want all-intra), threads (CONFIG_MULTITHREAD 1: on the
# embedder's, hirav/include/pthread.h), no libyuv, WebM, docs, tests, tools or examples.
set -e
top=$(pwd)
RV64_GCC=${RV64_GCC:-$HOME/opt/riscv64-elf-gcc15}
tmp=$top/hirav/.cfgtmp   # inside the tree: CMake records its command with the source path relative to the build folder,
rm -rf "$tmp"; mkdir -p "$tmp"   # so aom_codec_build_config() names no folder outside the repository
common="-DCONFIG_AV1_DECODER=0 -DCONFIG_MULTITHREAD=1 -DCONFIG_RUNTIME_CPU_DETECT=0 -DCONFIG_AV1_HIGHBITDEPTH=0
  -DCONFIG_LIBYUV=0 -DCONFIG_WEBM_IO=0 -DENABLE_DOCS=0 -DENABLE_EXAMPLES=0 -DENABLE_TESTS=0 -DENABLE_TOOLS=0 -DENABLE_APPS=0
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Release"
gcc=$RV64_GCC/bin/riscv64-unknown-elf-
(cd "$tmp" && mkdir g r && cd g && cmake "$top" -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_SYSTEM_PROCESSOR=riscv64 \
  -DCMAKE_C_COMPILER=${gcc}gcc -DCMAKE_CXX_COMPILER=${gcc}g++ -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
  -DAOM_TARGET_CPU=generic $common > /dev/null)
(cd "$tmp/r" && cmake "$top" -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_SYSTEM_PROCESSOR=riscv64 \
  -DCMAKE_C_COMPILER=${gcc}gcc -DCMAKE_CXX_COMPILER=${gcc}g++ -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
  -DCMAKE_C_FLAGS="-march=rv64gcv -mabi=lp64d" -DCMAKE_CXX_FLAGS="-march=rv64gcv -mabi=lp64d" \
  -DAOM_TARGET_CPU=riscv -DENABLE_RVV=1 $common > /dev/null)
for k in generic:g rvv:r; do
  d=hirav/config-${k%%:*}/config; b=$tmp/${k##*:}
  mkdir -p "$d"
  for f in aom_config.h aom_config.c aom_dsp_rtcd.h aom_scale_rtcd.h av1_rtcd.h aom_version.h; do cp "$b/config/$f" "$d/$f"; done
done
# (CMake did not see a RISC-V machine in a bare-metal compiler: the RVV build is one)
sed -i.bak 's/#define AOM_ARCH_RISCV 0/#define AOM_ARCH_RISCV 1/' hirav/config-rvv/config/aom_config.h
rm hirav/config-rvv/config/aom_config.h.bak
python3 - "$tmp/g/compile_commands.json" "$tmp/r/compile_commands.json" "$top" > hirav/sources.mk <<'PY'
import json, sys
g = sorted({x['file'] for x in json.load(open(sys.argv[1]))})
r = sorted({x['file'] for x in json.load(open(sys.argv[2]))})
top = sys.argv[3].rstrip('/') + '/'
rel = lambda fs: [f[len(top):] for f in fs if f.startswith(top) and f.endswith('.c') and not f.startswith(top + 'hirav/.cfgtmp/')]   # (not av1/ratectrl_rtc.cc: aom_av1_rc's)
common = sorted(set(rel(g)) & set(rel(r)))
rvv = sorted(f for f in set(rel(r)) - set(rel(g)) if '/highbd_' not in f)   # (8 bits: CMake lists them anyway)
print('# hirav/sources.mk -- written by hirav/gen_config.sh from libaom\'s CMake (compile_commands.json). Do not edit.')
print('# AOM_SRCS: the encoder library\'s C sources, every build; AOM_RVV_SRCS: the RVV builds\' too (RVV intrinsics, and')
print('# the RISC-V CPU detection). hirav/config-<generic|rvv>/config/aom_config.c besides.')
print('AOM_SRCS := \\')
print(' \\\n'.join('  ' + f for f in common))
print('AOM_RVV_SRCS := \\')
print(' \\\n'.join('  ' + f for f in rvv))
PY
rm -r "$tmp"
echo "hirav/config-generic, hirav/config-rvv and hirav/sources.mk written"
