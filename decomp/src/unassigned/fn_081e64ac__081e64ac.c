/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e64ac — S605 CM4 image, flash 0x081E64AC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e64ac__081e64ac.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r3, r0
 *   mov r4, r1
 *   ldr r2, [pc, #0x18]
 *   movs r1, #5
 *   mov r0, sp
 *   bl ext_08302488
 *   mov r2, r4
 *   mov r1, sp
 *   ldr r0, [pc, #0xc]
 *   bl ext_081e7b98
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x0830a98d  @ pool +0x20
 *   .word 0x0830a990  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e7b98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302488(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e64ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t r4;
    uint32_t slot[2];
    r3 = r0;
    r4 = r1;
    r2 = 0x0830a98du;
    r1 = 5u;
    r0 = (uint32_t)(uintptr_t)slot;
    r0 = ext_08302488(r0, r1, r2, r3);
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)slot;
    r0 = 0x0830a990u;
    r0 = ext_081e7b98(r0, r1, r2, r3);
    return r0;
}
