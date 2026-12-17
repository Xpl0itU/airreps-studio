/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08236978 — S605 CM4 image, flash 0x08236978, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08236978__08236978.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov.w r4, #0x400
 *   strd.w r1, r4, [sp]
 *   mov r3, r2
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #3
 *   bl ext_08305298
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x060999dc  @ pool +0x1c
 *   .word 0x08334b24  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08236978(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x400;
    uint32_t stack[2];
    uint32_t r3 = a2;
    uint32_t r1;
    uint32_t r0;

    stack[0] = a1;
    stack[1] = r4;
    (void)stack;
    r1 = 0x060999dc;
    r0 = 0x08334b24;
    (void)ext_08305298(r0, r1, 3, r3);
    return r4;
}
