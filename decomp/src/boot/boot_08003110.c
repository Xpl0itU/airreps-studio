/*
 * boot_08003110 — boot-region function at 0x08003110, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 1/1; frame-private stack bytes differed in 104 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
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
