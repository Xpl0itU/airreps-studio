/*
 * boot_0800a360 — boot region, flash 0x0800a360, 112 bytes.
 * HAND-WRITTEN candidate (Task HN), second form: the plain
 * byte loop diverged, and the disassembly shows why — the
 * original's three alignment paths do not copy len bytes.
 * The word path (src 4-aligned) and the halfword path
 * (src 2-aligned) copy whole words while the remaining count
 * is positive, i.e. ceil(len/4)*4 bytes for len > 0; the byte
 * path (src odd) flushes a full word per chunk from a
 * persistent stack buffer (the saved-r1 slot, initialised to
 * the entry src pointer's bytes): a partial chunk's
 * unwritten buffer bytes are whatever the previous chunk
 * left there. This candidate transcribes those semantics
 * exactly; the differential judges.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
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
