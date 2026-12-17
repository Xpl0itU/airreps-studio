/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835aa00 — S605 CM4 image, flash 0x0835AA00, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835aa00__0835aa00.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r1, r0
 *   ldrb.w r0, [r3, #-0x2]
 *   ldr r3, [pc, #0x10]
 *   add.w r0, r0, r0, lsl #1
 *   add.w r0, r3, r0, lsl #2
 *   bl ext_08342ebc
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14245830  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ebc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835aa00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    uint32_t r1;
    uint32_t r0;
    r3 = r3 + a0;
    r1 = a0;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 0x2);
    r3 = 0x14245830;
    r0 = r0 + (r0 << 1);
    r0 = r3 + (r0 << 2);
    (void)ext_08342ebc(r0, r1, a2, a3);
    return 0;
}
