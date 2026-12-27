/*
 * boot_0800a30a — boot region, flash 0x0800a30a, 62 bytes.
 * HAND-WRITTEN candidate (Task HN): flatten the 8-byte
 * {first, second} table at obj+0x14 into the output struct:
 * out[0] accumulates the second words, each first word is
 * appended at the moving cursor, and each second word is
 * also stored at cursor+0x3c; the walk ends at the entry
 * whose first word is 0, recording the index at out+0x64
 * and 0x200 at out+0x68 (halfword). Tranche 1 left this
 * INCONCLUSIVE (the terminating zero entry never occurred in
 * the seeded families); Task HN adds a directed case with a
 * planted terminating entry.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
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
