/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d1694 — S605 CM4 image, flash 0x082D1694, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d1694__082d1694.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r1
 *   ldr r1, [pc, #0x14]
 *   ldrb r1, [r1, r2]
 *   adds r1, #2
 *   add.w r1, r0, r1, lsl #3
 *   mov r0, r3
 *   bl ext_082d1678
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .word 0x0832c585  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d1678(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d1694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r1 = *(uint8_t *)((uintptr_t)0x0832c585u + a2);
    r1 = r1 + 2;
    r1 = a0 + (r1 << 3);
    uint32_t r0 = a1;
    r0 = ext_082d1678(r0, r1, a2, r3);
    r0 = r0 - 0;
    if (r0 != 0) r0 = 1;
    return r0;
}
