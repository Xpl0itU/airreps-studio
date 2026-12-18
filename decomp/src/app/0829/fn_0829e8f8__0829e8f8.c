/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0829e8f8 — S705 CM4 image, flash 0x0829E8F8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0829e8f8__0829e8f8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   ldrb r2, [r3, #0x18]
 *   ldr r3, [pc, #8]
 *   strb r2, [r3, #0x14]
 *   bl ext_08301ba8
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14241f20  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829e8f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0);
    r3 = r3 + a0;
    uint8_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    r3 = 0x14241f20;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = r2;
    uint32_t r0 = ext_08301ba8(a0, a1, a2, a3);
    return 0;
}
