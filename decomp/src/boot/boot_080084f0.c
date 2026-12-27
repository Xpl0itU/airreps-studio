/*
 * boot_080084f0 — boot-region function at 0x080084f0, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 4/4; frame-private stack bytes differed in 104 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_080084f0"), used))
void boot_080084f0(const uint32_t *src, uint32_t *dst)
{
    for (int i = 0; i < 4; i++)
        dst[i] = src[i];
}
