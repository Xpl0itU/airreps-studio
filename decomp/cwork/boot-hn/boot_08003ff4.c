/*
 * boot_08003ff4 — boot region, flash 0x08003ff4, 56 bytes.
 * HAND-WRITTEN candidate (Task HN): name lookup over the
 * record table at 0x04005F78. Each record carries a count
 * byte at +0x11 and the name at +0x12; the next record sits
 * +0xA from the current base. At most 7 records are scanned;
 * returns 1 on a full-length match, else 0. Tranche 1 failed
 * this only on the original's exit r1 (its walking pointer)
 * under the old strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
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
