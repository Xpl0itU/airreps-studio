/*
 * boot_08003110 — boot region, flash 0x08003110, 100 bytes.
 * HAND-WRITTEN candidate (Task HN): device-block byte setup.
 * Two base pointers are loaded from the struct at 0x04015000
 * (+0xac and +0xb0; the original reloads the +0xb0 pointer
 * before every store group, mirrored here). Tranche 1 failed
 * this only on push-residue stack writes under the old strict
 * full-register compare; the current runner gates on
 * AAPCS-observable state.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_08003110"), used))
uint32_t boot_08003110(void)
{
    const uint32_t s = 0x04015000u;
    volatile uint8_t *b1 = (volatile uint8_t *)(uintptr_t)
        *(const uint32_t *)(s + 0xac);
    b1[1] = 2;
    b1[2] = 0x80;
    b1[3] = 0x80;
    b1[0] = 1;
    b1[5] = 0x80;
    b1[4] = 0x3c;
#define B2() ((volatile uint8_t *)(uintptr_t)*(const uint32_t *)(s + 0xb0))
    B2()[0xa] = 0x9f;
    B2()[0xf] = 0x35;
    B2()[0xd] = 0x35;
    B2()[0xb] = 5;
    B2()[0xc] = 1;
    B2()[2] = 0x75;
    B2()[3] = 0x7a;
#undef B2
    *(volatile uint8_t *)(s + 0xc0) = 0x1e;
    *(volatile uint32_t *)(s + 0xd4) = 0;
    return 0;
}
