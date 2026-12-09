#!/bin/sh
# hirav/gen_tables.sh -- hirav/tables/ written again: the tables libaom makes once at run time (ratectrl.c's minq tables,
# rd.c's SAD-per-bit tables), made by its own code built upstream's way (AOM_HIRAV 0) on this machine and printed as
# constants (README.hira-v.md, "Pure"). Integers from libm's pow/log through IEEE doubles. Run from the top.
set -e
t=$(mktemp -d)
for f in gen_rc gen_rd gen_main; do
  cc -std=gnu11 -O1 -w -DAOM_HIRAV=0 -Ihirav/config-generic -I. -c hirav/$f.c -o "$t/$f.o"
done
cc -std=gnu11 -O1 -w -DAOM_HIRAV=0 -Ihirav/config-generic -I. -c av1/common/quant_common.c -o "$t/q.o"
cc "$t"/*.o -Wl,-dead_strip -Wl,-undefined,dynamic_lookup -o "$t/gen"
"$t/gen" hirav/tables
rm -r "$t"
echo "hirav/tables written"
