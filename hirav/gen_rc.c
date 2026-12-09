/* hirav/gen_rc.c -- (hirav/gen_tables.sh) ratectrl.c's own minq tables, made by its own code, printed as C.
 * Copyright (c) 2026 the Hira-V authors; under libaom's licence (BSD-2-Clause). */
#include "av1/encoder/ratectrl.c"
#include <stdio.h>
static void put(FILE *f, const char *name, const int *v, size_t n, const char *dims) {
  fprintf(f, "static const int %s%s = {", name, dims);
  for (size_t i = 0; i < n; i++) fprintf(f, "%s%d,", i % 16 ? " " : "\n  ", v[i]);
  fprintf(f, "\n};\n");
}
#define T(n) put(f, #n, &n[0][0][0], sizeof(n) / sizeof(int), "[MODE_NUM][RES_NUM][QINDEX_RANGE]")
#define R(n) put(f, #n, n, sizeof(n) / sizeof(int), "[QINDEX_RANGE]")
void hirav_gen_rc(FILE *f) {
  rc_init_minq_luts();
  fprintf(f, "/* minq_luts.inc -- written by hirav/gen_tables.sh from av1/encoder/ratectrl.c's own code. Do not edit. */\n");
  T(kf_low_motion_minq_8); T(kf_high_motion_minq_8); T(arfgf_low_motion_minq_8); T(arfgf_high_motion_minq_8);
  T(inter_minq_8); R(rtc_minq_8);
  T(kf_low_motion_minq_10); T(kf_high_motion_minq_10); T(arfgf_low_motion_minq_10); T(arfgf_high_motion_minq_10);
  T(inter_minq_10); R(rtc_minq_10);
  T(kf_low_motion_minq_12); T(kf_high_motion_minq_12); T(arfgf_low_motion_minq_12); T(arfgf_high_motion_minq_12);
  T(inter_minq_12); R(rtc_minq_12);
}
