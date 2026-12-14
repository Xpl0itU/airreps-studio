/*
 * boot_0800854c — boot-region function at 0x0800854C, promoted to C
 * (Task CE, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (96 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 1/1; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: natural-expression candidate (gen_band.py NAT backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-ce.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080084b4(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800854c"), used))
uint32_t boot_0800854c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    *(uint16_t *)(((uint8_t *)(uintptr_t)0x04021D34u + 48)) = (uint16_t)(a0 << 3);
    c1 = ext_080084b4(a1, 0x04021D34u, a0, (a0 << 3));
    return 0x00000000u;
}
