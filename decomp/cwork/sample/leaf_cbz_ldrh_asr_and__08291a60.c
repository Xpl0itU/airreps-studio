/*
 * leaf_cbz_ldrh_asr_and — S865 CM4 image, flash 0x08291A60, 14 bytes, leaf.
 * Module: profile-sequencing (locality). Names registry: names.json.
 *
 * Original:
 *   cbz   r0, ret
 *   ldrh  r3, [r0, #0x24]
 *   asr.w r1, r3, r1
 *   and   r0, r1, #1
 * ret: bx lr
 * i.e. extract bit `shift` of the u16 field at offset 0x24 of the
 * struct pointed to by r0; a NULL struct yields the caller's r0
 * unchanged (0), which is also the natural C result of the guard.
 *
 * Status: STAGED — UNVERIFIED candidate for tools/cprobe.py
 * (Task AE; compilation was blocked by the VM exec write fault,
 * see cwork/FEASIBILITY.md). Not counted in the ledger.
 */
#include <stddef.h>
#include <stdint.h>

int leaf_cbz_ldrh_asr_and(const void *obj, int shift)
{
    if (obj == NULL) {
        return 0;
    }
    uint16_t field = *(const uint16_t *)((const uint8_t *)obj + 0x24);
    return ((int32_t)field >> shift) & 1;
}
