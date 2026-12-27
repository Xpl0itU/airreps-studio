/*
 * boot_0800b634 — boot-region function at 0x0800b634, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 3/3; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800b634"), used))
void boot_0800b634(uint32_t arg)
{
    volatile uint32_t *p = (volatile uint32_t *)0xA0070000u;
    uint32_t v = p[0];
    if (arg == 0 && (p[1] & 1))
        v |= 0x10;
    p[0] = v | 8;
}
