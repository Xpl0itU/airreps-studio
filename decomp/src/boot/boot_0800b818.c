/*
 * boot_0800b818 — boot-region function at 0x0800b818, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_0800b818"), used))
uint32_t boot_0800b818(uint32_t *save)
{
    uint32_t v;
    __asm volatile ("mrs %0, basepri_max" : "=r" (v));
    *save = v;
    if (v != 0x10u) {
        __asm volatile ("msr basepri, %0" :: "r" (0x10u) : "memory");
        __asm volatile ("dmb sy" ::: "memory");
        __asm volatile ("isb sy" ::: "memory");
    }
    return 0;
}
