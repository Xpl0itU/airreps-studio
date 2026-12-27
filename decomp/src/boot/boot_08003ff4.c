/*
 * boot_08003ff4 — boot-region function at 0x08003ff4, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 10/10; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_08003ff4"), used))
uint32_t boot_08003ff4(const uint8_t *s)
{
    const uint8_t *rec = (const uint8_t *)0x04005F78u;
    int32_t n = 8;
    for (;;) {
        if (--n == 0)
            return 0;
        uint32_t cnt = rec[0x11];
        uint32_t i = 0;
        while (i < cnt && s[i] == rec[0x12 + i])
            i++;
        if (i == cnt)
            return 1;
        rec += 0xA;
    }
}
