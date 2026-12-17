/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b0f3c — S605 CM4 image, flash 0x082B0F3C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b0f3c__082b0f3c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldrh r3, [r1]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #6
 *   add r1, r3
 *   add.w r0, r0, r4, lsl #3
 *   bl ext_08305718
 *   lsls r4, r4, #3
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3, r4]
 *   pop {r4, pc}
 *   .word 0xb0010374  @ pool +0x20
 *   .word 0xb001037a  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b0f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    uint32_t r0 = 0xb0010374u;
    uint32_t r2 = 6;
    uint32_t r1 = a1 + r3;
    r0 = r0 + (r4 << 3);
    r0 = ext_08305718(r0, r1, r2, a3);
    r4 = r4 << 3;
    r3 = 0xb001037au;
    r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r4) = (uint8_t)r2;
    return r0;
}
