/*
 * boot_0800a75c — boot-region function at 0x0800a75c, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (112 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 8 plan(s)); full block coverage 17/17; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a75c"), used))
uint32_t boot_0800a75c(uint32_t arg)
{
    uint32_t sel = arg & 7;
    uint32_t fld = arg & 0x38;
    uint32_t off, bit;
    if (sel == 2)
        off = 0x288;
    else if (sel == 5)
        off = 0x284;
    else
        return 0;
    if (fld == 0x10)
        bit = 0;
    else if (fld == 0x18)
        bit = 8;
    else if (fld == 0x28)
        bit = 16;
    else
        return 0;
    volatile uint32_t *p = (volatile uint32_t *)(0xA2020000u + off);
    *p = *p & ~(1u << bit);
    return 0;
}
