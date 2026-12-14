/*
 * boot_08008524 — boot-region function at 0x08008524, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08008524"), used))
int32_t boot_08008524(uint32_t a, uint32_t b)
{
    volatile uint8_t *base = (volatile uint8_t *)0x04021D34u;
    if (a > 6u)
        return -6;
    if (b > 2u)
        return -11;
    base[0x32] = (uint8_t)a;
    base[0x33] = (uint8_t)b;
    return 0;
}
