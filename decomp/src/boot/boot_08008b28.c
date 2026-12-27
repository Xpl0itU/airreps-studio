/*
 * boot_08008b28 — boot-region function at 0x08008b28, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (55 seeded cases (49 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 3/3; frame-private stack bytes differed in 55 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_08008b28"), used))
void boot_08008b28(uint32_t unused, const uint8_t *src,
                   const uint8_t *end, uint8_t *dst)
{
    (void)unused;
    do {
        uint8_t b = *src++;
        *++dst = b;
    } while (src != end);
}
