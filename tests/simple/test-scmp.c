// RUN: %clam -O2 --crab-dom=zones --crab-check=assert --crab-sanity-checks "%s" 2>&1 | OutputCheck %s
// CHECK: ^3  Number of total safe checks$
// CHECK: ^0  Number of total error checks$
// CHECK: ^0  Number of total warning checks$

#include "clam/clam.h"

extern int nd_int(void);
extern long long nd_i64(void);
extern unsigned nd_uint(void);

int main(void) {
  int a = nd_int();
  int b = nd_int();
  __CRAB_assume(a < b);
  int r = (a < b) ? -1 : ((a > b) ? 1 : 0);

  // Mixed result/operand width: InstCombine folds to llvm.scmp.i32.i64.
  long long a64 = nd_i64();
  long long b64 = nd_i64();
  __CRAB_assume(a64 > b64);
  int r64 = (a64 < b64) ? -1 : ((a64 > b64) ? 1 : 0);
  __CRAB_assert(r64 == 1);

  unsigned u = nd_uint();
  unsigned v = nd_uint();
  __CRAB_assume(u == v);
  int ur = (u < v) ? -1 : ((u > v) ? 1 : 0);

  unsigned u2 = nd_uint();
  unsigned v2 = nd_uint();
  int ur2 = (u2 < v2) ? -1 : ((u2 > v2) ? 1 : 0);

  int sum = r + ur + ur2;
  __CRAB_assert(sum >= -2);
  __CRAB_assert(sum <= 0);
  return sum + r64;
}
