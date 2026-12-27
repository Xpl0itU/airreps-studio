/*
 * boot_0800a4b4 — boot-region function at 0x0800a4b4, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (107 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 3 plan(s)); full block coverage 7/7; frame-private stack bytes differed in 107 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a4b4"), used))
int32_t boot_0800a4b4(const uint32_t *obj, uint32_t x)
{
    const uint32_t *t = (const uint32_t *)(uintptr_t)
        *(const uint32_t *)((const uint8_t *)obj + 0x14);
    uint32_t acc = 0;
    uint32_t i = 0;
    uint32_t prod = t[0] * t[1];
    for (;;) {
        if (x <= prod) {
            uint32_t d = t[2 * i];
            return (int32_t)(acc + (d ? x / d : 0));
        }
        if (t[2 * i] == 0)
            return -1;
        acc += t[2 * i + 1];
        x -= prod;
        i++;
        prod = t[2 * i] * t[2 * i + 1];
    }
}
