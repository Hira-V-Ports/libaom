/* hirav/gen_rd.c -- (hirav/gen_tables.sh) rd.c's own SAD-per-bit tables, made by its own code, printed as C.
 * Copyright (c) 2026 the Hira-V authors; under libaom's licence (BSD-2-Clause). */
#include "av1/encoder/rd.c"
#include <stdio.h>
static void put(FILE *f, const char *name, const int *v, size_t n) {
  fprintf(f, "static const int %s[QINDEX_RANGE] = {", name);
  for (size_t i = 0; i < n; i++) fprintf(f, "%s%d,", i % 16 ? " " : "\n  ", v[i]);
  fprintf(f, "\n};\n");
}
void hirav_gen_rd(FILE *f) {
  init_me_luts();
  fprintf(f, "/* me_luts.inc -- written by hirav/gen_tables.sh from av1/encoder/rd.c's own code. Do not edit. */\n");
  put(f, "sad_per_bit_lut_8", sad_per_bit_lut_8, QINDEX_RANGE);
  put(f, "sad_per_bit_lut_10", sad_per_bit_lut_10, QINDEX_RANGE);
  put(f, "sad_per_bit_lut_12", sad_per_bit_lut_12, QINDEX_RANGE);
}
