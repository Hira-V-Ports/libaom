# libaom in Hira-V

libaom is the Alliance for Open Media's AV1 codec library, and Hira-V's AV1 encoder library is built on its encoder:
**av1.lib**, in Hira-V's `software/lib/av1/`, documented in Hira-V's `docs/AV1.md`. (Hira-V decodes AV1 with dav1d,
`software/ports/dav1d`.)

| | |
|---|---|
| Upstream | https://aomedia.googlesource.com/aom |
| Version | **3.15.3** (tag `v3.15.3`), this branch `hirav` on top of it |
| Licence | BSD-2-Clause (`LICENSE`) and the Alliance for Open Media Patent License 1.0 (`PATENTS`) |

## What is built

The ENCODER alone (`CONFIG_AV1_DECODER 0`), 8 bits (`CONFIG_AV1_HIGHBITDEPTH 0`), with good quality, real time and
all-intra (not `CONFIG_REALTIME_ONLY`: AVIF stills want all-intra), threads (`CONFIG_MULTITHREAD 1`), static CPU dispatch
(`CONFIG_RUNTIME_CPU_DETECT 0`), no libyuv, WebM, tools, tests or examples. `hirav/gen_config.sh` runs libaom's CMake
for two targets and writes what it generates into `hirav/config-generic/config/` (the C code: the Tang, the RV64 floor,
the host's tests) and `hirav/config-rvv/config/` (the K3 and the Blackhole: libaom's RVV intrinsics -- motion
compensation, CDEF, Wiener filtering), and the sources CMake compiles into `hirav/sources.mk`. Every Hira-V change is
under `AOM_HIRAV` (set by Hira-V's build), so upstream's own build is untouched.

## What `hirav` changes

**Pure.** A Hira-V library is one copy of code and data shared by every process, with no MMU, so it may have nothing
writable. libaom's writable state, and where each now is:

| libaom's | Now |
|---|---|
| `OD_DIVU_SMALL_CONSTS`, `av1_inv_txfm_shift_ls`, `av1_fwd_txfm_shift_ls`, `av1_nz_map_ctx_offset`, `ref_frame_map`, the `has_tr_*` / `has_bl_*` tables, `prune_2D_adaptive_thresholds`' arrays: only ever read, but not declared so | `const` (every build, upstream's too: the compiler checks nothing writes them) |
| `reconintra.c`'s `pred` / `dc_pred` function tables, filled once | **constant**: a static initializer of the same functions |
| `ratectrl.c`'s minq tables, `rd.c`'s SAD-per-bit tables, made once from formulas | **constant**: made at build time by their own code (`hirav/gen_tables.sh`, `hirav/tables/*.inc`) |
| `aom_once()`'s flags (the static CPU dispatch, the tables above) | gone: what is left to run once does nothing |
| the worker interface (`aom_set_worker_interface`) | constant; setting it is refused (the threads come through `pthread.h`, below) |
| `superres_scale.c`'s two random seeds (resize / superres in random mode) | **per process**: a block the embedder keeps by key (`aom_hirav_process_state`, Hira-V: libu's `u::proc_local`) |

**Threads** (`hirav/include/pthread.h`, found before the C library's): a Hira-V library cannot start a thread, so
`pthread_create()` hands libaom's worker loop to one of the helper threads the program gave the encoder (Hira-V's
`av1::Threads`); mutexes and condition variables are futex words. The embedder defines the `aom_hirav_*` functions
(Hira-V: `software/lib/av1-dec/threads.cpp`, built into av1.lib too).

## A repository of its own

This folder is a submodule of Hira-V from a fork of libaom (branch `hirav`), as `software/ports/dav1d` is.
