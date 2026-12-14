/*
 * boot_0800a5c4 — boot-region function at 0x0800a5c4, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_0800a5c4"), used))
void boot_0800a5c4(void)
{
    volatile uint32_t *blk = (volatile uint32_t *)0xA2050000u;
    if (blk[1] & 1u) {
        blk[1] &= ~1u;
        blk[0x2c / 4] &= ~1u;
        blk[0] |= 0x100u;
        blk[0] &= ~1u;
        blk[0] &= ~(1u << 24);
        blk[0x30 / 4] &= ~1u;
        blk[0x34 / 4] &= ~1u;
    }
}
