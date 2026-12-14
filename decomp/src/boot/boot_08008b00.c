/*
 * boot_08008b00 — boot-region function at 0x08008b00, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08008b00"), used))
int32_t boot_08008b00(const uint8_t *a, const uint8_t *b, uint32_t n)
{
    register const uint8_t *bb __asm__ ("r1") = b - 1;
    register uint32_t i __asm__ ("r4") = 0;
    for (;;) {
        uint8_t x, y;
        if (i == n)
            return 0;
        x = a[i];
        i++;
        y = bb[i];
        if (x != y)
            return (int32_t)x - (int32_t)y;
    }
}
