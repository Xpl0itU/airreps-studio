/*
 * boot_08003230 — boot region, flash 0x08003230, 60 bytes.
 * HAND-WRITTEN candidate (Task HN) correcting the tranche-1
 * candidate Task CE refuted: the original subtracts 1 from the
 * argument before the TBB dispatch, so the table cases are
 * arg 1 -> +0, arg 2 -> +8, arg 4 -> +0x10, arg 8 -> +0x18
 * (tranche 1 had 7 -> +0x18 and 8 -> +0x10 swapped at the top
 * end); arg 0x10 is handled past the table (+0x20).
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_08003230"), used))
uint32_t boot_08003230(uint32_t arg)
{
    uint32_t v = *(const uint32_t *)(0x04015000u + 0x16c);
    if (v == 0)
        return 0;
    switch (arg) {
    case 1: return v;
    case 2: return v + 8u;
    case 4: return v + 0x10u;
    case 8: return v + 0x18u;
    case 0x10: return v + 0x20u;
    default: return 0;
    }
}
