/*
 * boot_08008960 — boot-region function at 0x08008960, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08008960"), used))
void boot_08008960(void)
{
    register volatile uint32_t *reg __asm__ ("r2") =
        (volatile uint32_t *)0xA0020004u;
    register uint32_t v __asm__ ("r3");
    v = *reg;
    v |= 0x10u;
    *reg = v;
}
