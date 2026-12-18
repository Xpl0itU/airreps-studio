/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 3/3 blocks (128 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py; record: decomp/cwork/adjudication-dm-batch.json.
 * leaf_cbz_ldrh_asr_and__08291a60 — S865 CM4 image, flash 0x08291A60.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate source: decomp/cwork/sample/leaf_cbz_ldrh_asr_and__08291a60.c.
 *
 * Original disassembly:
 *   cbz   r0, ret
 *   ldrh  r3, [r0, #0x24]
 *   asr.w r1, r3, r1
 *   and   r0, r1, #1
 *   ret: bx lr
 *   i.e. extract bit `shift` of the u16 field at offset 0x24 of the
 *   struct pointed to by r0; a NULL struct yields the caller's r0
 *   unchanged (0), which is also the natural C result of the guard.
 */
#include <stddef.h>
#include <stdint.h>

int leaf_cbz_ldrh_asr_and__08291a60(const void *obj, int shift)
{
    if (obj == NULL) {
        return 0;
    }
    uint16_t field = *(const uint16_t *)((const uint8_t *)obj + 0x24);
    return ((int32_t)field >> shift) & 1;
}
