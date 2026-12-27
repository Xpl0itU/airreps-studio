/*
 * boot_08003230 — boot-region function at 0x08003230, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 11/11; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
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
