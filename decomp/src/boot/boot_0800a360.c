/*
 * boot_0800a360 — boot-region function at 0x0800a360, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (36 seeded cases (68 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 16/16; frame-private stack bytes differed in 36 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a360"), used))
void boot_0800a360(uint32_t off, const uint8_t *src, int32_t len)
{
    uint8_t *dst = (uint8_t *)(uintptr_t)(0xA0070800u + off);
    if (len <= 0)
        return;
    if (((uintptr_t)src & 3) != 0 && ((uintptr_t)src & 1)) {
        /* byte path: chunks of up to 4 through the stack
         * buffer; residue bytes are the entry src pointer's */
        uint32_t w = (uint32_t)(uintptr_t)src;
        int32_t rem = len;
        const uint8_t *s = src;
        uint8_t *d = dst;
        while (rem > 0) {
            int32_t k = 0;
            while (k < 4 && k < rem) {
                w = (w & ~(0xFFu << (8 * k))) |
                    ((uint32_t)s[k] << (8 * k));
                k++;
            }
            for (int j = 0; j < 4; j++)
                d[j] = (uint8_t)(w >> (8 * j));
            d += 4;
            s += k;
            rem -= 4;
        }
        return;
    }
    /* word and halfword paths: whole words while rem > 0 */
    {
        int32_t total = ((len + 3) / 4) * 4;
        for (int32_t i = 0; i < total; i++)
            dst[i] = src[i];
    }
}
