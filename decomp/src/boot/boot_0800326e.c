/*
 * boot_0800326e — boot-region function at 0x0800326e, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (114 seeded cases (1 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 11 plan(s)); full block coverage 13/13; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800326e"), used))
void boot_0800326e(uint32_t *ctx, uint32_t val, uint32_t base, uint8_t *buf)
{
    buf[0x184] = 0;
    if (val == 0) {
        uint8_t *p = (uint8_t *)(uintptr_t)*ctx;
        *p = '0';
        *ctx = (uint32_t)(uintptr_t)p + 1;
        return;
    }
    if (base == 0) {
        if (val <= 9) {
            /* the original stores the digit into the buffer
             * first, then copies it out through ctx */
            uint8_t *p = (uint8_t *)(uintptr_t)*ctx;
            buf[0x183] = (uint8_t)('0' + val);
            *p = buf[0x183];
            *ctx = (uint32_t)(uintptr_t)p + 1;
        }
        return;
    }
    {
        const uint8_t *hex = (const uint8_t *)0x0400619Cu;
        uint8_t *q = buf + 0x184;
        uint32_t v = val;
        do {
            uint32_t digit = v % base;
            v /= base;
            if (digit > 9) {
                if (base == 16)
                    *--q = hex[digit - 10];
                /* digit > 9 with base != 16: dropped, no store */
            } else {
                *--q = (uint8_t)(digit + 0x30);
            }
        } while (v != 0);
        {
            uint8_t *src = q - 1;
            for (;;) {
                uint8_t c = *++src;
                if (c == 0)
                    break;
                *(uint8_t *)(uintptr_t)*ctx = c;
                *ctx += 1;
            }
        }
    }
}
