/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0829388c — S605 CM4 image, flash 0x0829388C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0829388c__0829388c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   str r0, [sp]
 *   mov r4, r0
 *   ldrb r3, [r5, #0x10]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_081fce10
 *   strb r4, [r5, #0x10]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14241438  @ pool +0x1c
 *   .word 0x060316cc  @ pool +0x20
 *   .word 0x0832a0fc  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fce10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829388c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x14241438u;
    uint32_t sp0 = a0;
    uint32_t r4 = a0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x10);
    uint32_t r1 = 0x060316ccu;
    uint32_t r0 = 0x0832a0fcu;
    uint32_t r2 = 2u;
    r0 = ext_081fce10(r0, r1, r2, r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x10) = (uint8_t)r4;
    (void)sp0;
    return r0;
}
