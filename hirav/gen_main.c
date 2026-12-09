/* hirav/gen_main.c -- (hirav/gen_tables.sh) the tables libaom makes once at run time, written as constants into DIR.
 * Copyright (c) 2026 the Hira-V authors; under libaom's licence (BSD-2-Clause). */
#include <stdio.h>
#include <stdlib.h>
void hirav_gen_rc(FILE *f);
void hirav_gen_rd(FILE *f);
static FILE *out(const char *dir, const char *name) {
  char p[1024];
  snprintf(p, sizeof p, "%s/%s", dir, name);
  FILE *f = fopen(p, "w");
  if (!f) { perror(p); exit(1); }
  return f;
}
int main(int argc, char **argv) {
  const char *dir = argc > 1 ? argv[1] : "hirav/tables";
  FILE *f = out(dir, "minq_luts.inc");
  hirav_gen_rc(f);
  fclose(f);
  f = out(dir, "me_luts.inc");
  hirav_gen_rd(f);
  fclose(f);
  return 0;
}
