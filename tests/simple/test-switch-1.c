// RUN: %clam -O0 --crab-dom=zones --crab-check=assert --crab-sanity-checks "%s" 2>&1 | OutputCheck %s
// CHECK: ^1  Number of total safe checks$
// CHECK: ^0  Number of total error checks$
// CHECK: ^0  Number of total warning checks$
#include "clam/clam.h"

// Crab must relate x and y across the join of a lowered switch.
//
// The case bodies relate x and y via __CRAB_assume rather than direct
// arithmetic: otherwise LLVM threads the comparison through the phis and
// folds the assertion to __CRAB_assert(1) before crab sees it, leaving this
// test asserting nothing. Keeping the relations in __CRAB_assume puts the
// lowered switch and assertion in front of crab.
int main () {
  int x = nd_int();
  int y = nd_int();
  int v = nd_int();
  switch (v) {
  case 1:
    __CRAB_assume(y == x + 1);
    break;
  case 2:
    __CRAB_assume(y == x + 2);
    break;
  case 3:
    __CRAB_assume(y == x + 3);
    break;
  default:
    __CRAB_assume(y == x + 4);
  }

  __CRAB_assert(y >= x+1);

  return 0;
}
