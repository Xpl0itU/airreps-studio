/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical; directed stack cases compared=3 fail=None
 * Coverage: basic-block coverage 1/1 blocks (128 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py; record: decomp/cwork/adjudication-dm-batch.json.
 * leaf_ldr_movs_str_str__082331d8 — S865 CM4 image, flash 0x082331D8.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate source: decomp/cwork/dm/fn_082331d8__082331d8.c.
 *
 * Original disassembly:
 *   ldr r1, [sp]
 *   movs r2, #0
 *   str r2, [r3]
 *   str r2, [r1]
 *   str r2, [r3, #4]
 *   str r2, [r1, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_movs_str_str__082331d8(uint32_t a0, uint32_t a1, uint32_t a2,
                     uint32_t *a3, uint32_t *stack_arg)
{
    a3[0] = 0;
    stack_arg[0] = 0;
    a3[1] = 0;
    stack_arg[1] = 0;
    return a0;
}
