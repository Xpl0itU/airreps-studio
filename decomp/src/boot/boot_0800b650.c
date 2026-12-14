/*
 * boot_0800b650 — boot-region function at 0x0800B650, promoted to C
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

uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b650"), used))
uint32_t boot_0800b650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t c2;
    uint32_t t3;
    uint32_t c4;
    uint32_t t5;
    t1 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 198));
    c2 = ext_0800b634(t1, a1, a2, a3);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070800u)) = (uint32_t)a1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070000u + 16)) = (uint32_t)0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070000u + 20)) = (uint32_t)0x00000001u;
    t3 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 198));
    c4 = ext_0800b5e8(t3, a1, 0x00000001u, 0xA0070000u);
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070800u));
    return ((t5 >> 8) & 0x000000FFu);
}
