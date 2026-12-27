/*
 * boot_0800a30a — boot-region function at 0x0800a30a, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (7 seeded cases (104 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 7 plan(s)); full block coverage 4/4; frame-private stack bytes differed in 7 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a30a"), used))
void boot_0800a30a(const uint32_t *obj, uint32_t *out)
{
    const uint32_t *t = (const uint32_t *)(uintptr_t)
        *(const uint32_t *)((const uint8_t *)obj + 0x14);
    uint32_t *dst = out;
    *dst++ = 0;
    uint32_t i = 0;
    for (;;) {
        const uint32_t *e = t + 2 * i;
        if (e[0] == 0) {
            *(uint32_t *)((uint8_t *)out + 0x64) = i;
            *(uint16_t *)((uint8_t *)out + 0x68) = 0x200;
            return;
        }
        *dst++ = e[0];
        dst[0x3c / 4] = e[1];
        i++;
        out[0] += e[1];
    }
}
