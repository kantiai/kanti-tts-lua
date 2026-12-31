/* LuaRocks picks the compiler flags. The voice needs strict arithmetic, so ask for it here. */
#if defined(__clang__)
#pragma clang fp contract(off)
#elif defined(__GNUC__)
#pragma GCC optimize ("no-fast-math", "fp-contract=off", "wrapv", "no-strict-aliasing")
#endif
#define KT_WEIGHTS "kt_weights.h"
#include "kt.c"
