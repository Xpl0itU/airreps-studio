/*
 * boot_0800a60c — boot-region function at 0x0800a60c, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (109 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 5 plan(s)); full block coverage 5/5; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a60c"), used))
uint32_t boot_0800a60c(void)
{
    const volatile uint32_t *s = (const uint32_t *)0xA2050000u;
    uint32_t v28 = s[0x28 / 4];
    uint32_t v38 = s[0x38 / 4];
    if (v28 == 0x0DE517ABu) {
        if (v38 == 0x0DE517ABu - 2)
            return 0;
    }
    if (v28 != 0x0F1FAA4Eu)
        return 0;
    return (v38 - 0x0F1FAA4Cu) == 0 ? 1 : 0;
}
