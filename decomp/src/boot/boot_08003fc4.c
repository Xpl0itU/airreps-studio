/*
 * boot_08003fc4 — boot-region function at 0x08003fc4, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (8 seeded cases (103 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 7 plan(s)); full block coverage 6/6; frame-private stack bytes differed in 8 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_08003fc4"), used))
uint32_t boot_08003fc4(uint32_t key, const uint32_t *t)
{
    key &= 0x07FFFFFFu;
    for (uint32_t i = 0;; i++) {
        if (t[2 * (i + 1) + 1] == 0)
            return t[2 * i + 1];
        if (t[2 * i] > key)
            continue;
        if (t[2 * (i + 1)] > key)
            return t[2 * i + 1];
    }
}
