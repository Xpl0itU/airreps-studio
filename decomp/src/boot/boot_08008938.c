/*
 * boot_08008938 — boot-region function at 0x08008938, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08008938"), used))
void boot_08008938(uint32_t mode)
{
    register volatile uint32_t *reg __asm__ ("r3") =
        (volatile uint32_t *)0xA0020004u;
    register uint32_t v __asm__ ("r2");
    v = *reg;
    v &= ~0x300u;
    *reg = v;
    if (mode == 1u) {
        v = *reg;
        v |= 0x100u;
        *reg = v;
    } else if (mode == 2u) {
        v = *reg;
        v |= 0x200u;
        *reg = v;
    }
}
