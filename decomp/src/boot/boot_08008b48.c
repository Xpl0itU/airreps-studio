/*
 * boot_08008b48 — boot-region function at 0x08008b48, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 8/8; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_08008b48"), used))
int32_t boot_08008b48(const uint8_t *a, const uint8_t *b, uint32_t n)
{
    if (n == 0)
        return 0;
    const uint8_t *end = a + n;
    for (;;) {
        uint8_t x = *a++;
        uint8_t y = *b++;
        if (x != y)
            return (int32_t)x - (int32_t)y;
        if (a == end)
            return (int32_t)x - (int32_t)y;
        if (x == 0)
            return (int32_t)x - (int32_t)y;
    }
}
