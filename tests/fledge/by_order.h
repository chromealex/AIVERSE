// Sums of tests whose input depends on the order in which a compiler works out the arguments of a call: GCC goes from the last to the first, Clang
// from the first to the last. A test that writes `f(random(), random())` sees other numbers with each. The first sum is that of the C++ which the
// Fledge code took the place of (GCC). The second was recorded with Clang from the Fledge code that gives the first one.
// New tests take one random number in a statement and need no second sum.
#pragma once
#ifdef __clang__
#define BY_ORDER(gcc, clang) (clang)
#else
#define BY_ORDER(gcc, clang) (gcc)
#endif
