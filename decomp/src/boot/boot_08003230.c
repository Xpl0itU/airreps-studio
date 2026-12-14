/*
 * boot_08003230 — boot-region function at 0x08003230, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08003230"), used))
uint32_t boot_08003230(uint32_t arg)
{
    uint32_t v = *(const uint32_t *)(0x04015000u + 0x16c);
    if (v == 0)
        return 0;
    if (arg > 8u)
        return arg == 0x10u ? v + 0x20u : 0u;
    switch (arg) {
    case 1: return v;
    case 2: return v + 8u;
    case 4: return v + 0x10u;
    case 7: return v + 0x18u;
    default: return 0u;
    }
}
