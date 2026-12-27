/*
 * boot_0800326e — boot region, flash 0x0800326e, 102 bytes.
 * HAND-WRITTEN candidate (Task HN) correcting the tranche-1
 * candidate Task CE refuted: with base (argument 2) == 0 and a
 * non-zero value, the original's UDIV-by-zero yields quotient
 * 0 and remainder == value, so it emits a single digit when
 * value <= 9 and nothing when value > 9, then returns; the
 * tranche-1 candidate's transformed loop never terminated on
 * that input. The base == 0 arm below mirrors the original
 * exactly. (Digit production for base != 16 with digit > 9
 * drops the digit with no store, as in the original.)
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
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
