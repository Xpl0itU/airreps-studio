/*
 * fn_08303ab0 — S865 CM4 image, flash 0x08303ab0, 14 bytes.
 * Task DM hand candidate: FP-register-aware signature (hardfp:
 * float argument/return in s0) with the sign-bit clear done on
 * the bit representation, matching the listing's GPR round-trip.
 *
 * Original disassembly:
 *   vmov.w r3, s0
 *   bic.w r3, r3, #0x80000000
 *   vmov.w s0, r3
 *   bx lr
 */
#include <stdint.h>
#include <string.h>

float fn_08303ab0(float x)
{
    uint32_t u;
    memcpy(&u, &x, sizeof(u));
    u &= 0x7fffffffu;
    memcpy(&x, &u, sizeof(x));
    return x;
}
