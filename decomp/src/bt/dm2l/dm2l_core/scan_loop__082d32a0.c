/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — Promoted under the relaxed standard on the directed valid-object corpus: 5/5 directed list cases PASS (match-first, match-second, no-match, zero-key, empty list), block coverage 6/6 including the directed runs; the std families contributed only 1-2 comparable cases because the original faults on garbage list pointers by design.
 * Coverage: basic-block coverage 6/6 blocks (2 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py (directed_list mode); record: decomp/cwork/adjudication-dm-batch.json.
 * scan_loop__082d32a0 — S865 CM4 image, flash 0x082D32A0.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate source: decomp/cwork/residue2/fn_082d32a0__082d32a0.c.
 *
 * Original disassembly:
 *   ldr r3, [r1, #4]
 *   .L82d32a2_082d32a0:
 *   cmp r1, r3
 *   beq .L82d32b6_082d32a0
 *   ldr r2, [r3, #8]
 *   cmp r2, r0
 *   bne .L82d32b2_082d32a0
 *   add.w r0, r3, #8
 *   bx lr
 *   .L82d32b2_082d32a0:
 *   ldr r3, [r3, #4]
 *   b .L82d32a2_082d32a0
 *   .L82d32b6_082d32a0:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082d32a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t r0 = a0;
    uint32_t r2;

L82d32a2_082d32a0:
    if (a1 == r3) {
        goto L82d32b6_082d32a0;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    if (r2 == r0) {
        return r3 + 8;
    }

L82d32b2_082d32a0:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    goto L82d32a2_082d32a0;

L82d32b6_082d32a0:
    return 0;
}
