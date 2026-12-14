/*
 * fn_083046e8 — S865 CM4 image, flash 0x083046e8, 6 bytes.
 * Task DM hand candidate: FP-register-aware signature (softfp:
 * float argument/return in s0), from the listing.
 *
 * Original disassembly:
 *   vsqrt.f32 s0, s0
 *   bx lr
 */
#include <math.h>

float fn_083046e8(float x)
{
    return sqrtf(x);
}
