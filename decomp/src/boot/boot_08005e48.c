/*
 * boot_08005e48 — boot-region function at 0x08005e48, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08005e48"), used))
uint32_t boot_08005e48(const char *s)
{
    register const char *p __asm__ ("r3") = s;
    char c;
    do {
        c = *p++;
    } while (c);
    return (uint32_t)(p - s - 1);
}
