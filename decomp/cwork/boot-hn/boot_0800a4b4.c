/*
 * boot_0800a4b4 — boot region, flash 0x0800a4b4, 70 bytes.
 * HAND-WRITTEN candidate (Task HN): cumulative interval
 * search over the 8-byte {first, second} table at obj+0x14.
 * Each entry spans first*second of the value range; the
 * result accumulates whole entries' second fields plus the
 * within-entry quotient. A zero first field on the walk
 * returns -1. (Hardware UDIV-by-zero yields 0, mirrored by
 * the explicit guard.) Tranche 1 failed this only on the
 * original's exit r2 (the running product) under the old
 * strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a4b4"), used))
int32_t boot_0800a4b4(const uint32_t *obj, uint32_t x)
{
    const uint32_t *t = (const uint32_t *)(uintptr_t)
        *(const uint32_t *)((const uint8_t *)obj + 0x14);
    uint32_t acc = 0;
    uint32_t i = 0;
    uint32_t prod = t[0] * t[1];
    for (;;) {
        if (x <= prod) {
            uint32_t d = t[2 * i];
            return (int32_t)(acc + (d ? x / d : 0));
        }
        if (t[2 * i] == 0)
            return -1;
        acc += t[2 * i + 1];
        x -= prod;
        i++;
        prod = t[2 * i] * t[2 * i + 1];
    }
}
