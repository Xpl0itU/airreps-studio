/*
 * fn_08305330 — S865 CM4 image, flash 0x08305330, 18 bytes.
 * Task DM hand candidate: FP-register-aware signature (hardfp:
 * double argument/return in d0; the listing also echoes d0's
 * words into r0/r1), from the listing.
 *
 * Original disassembly:
 *   vmov.w r0, r1, d0
 *   vmov.w r2, s0
 *   bic.w r3, r1, #0x80000000
 *   vmov.w d0, r2, r3
 *   bx lr
 */
#include <math.h>

double fn_08305330(double x)
{
    return fabs(x);
}
