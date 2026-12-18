/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 4/4 blocks (128 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py; record: decomp/cwork/adjudication-dm-batch.json.
 * word_copy_loop__082a35e4 — S865 CM4 image, flash 0x082A35E4.
 * Module: bt/dm2l/dm2l_event [locality]. Names registry: names.json.
 * Candidate source: decomp/cwork/dm/fn_082a35e4__082a35e4.c.
 *
 * Original disassembly:
 *   movs r3, #1
 *   adds r0, #3
 *   cmp r3, #0x29
 *   bne loop
 *   bx lr
 *   loop:
 *   ldrsb r2, [r1, r3]
 *   cmp r2, #0x7f
 *   strbne r2, [r0, r3]
 *   adds r3, #1
 *   b cmp
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__082a35e4(uint32_t a0, uint32_t a1)
{
    uint32_t out = a0 + 3;
    for (uint32_t i = 1; i != 0x29; i++) {
        int8_t c = *(int8_t *)(uintptr_t)(a1 + i);
        if (c != 0x7f) {
            *(uint8_t *)(uintptr_t)(out + i) = (uint8_t)c;
        }
    }
    return out;
}
