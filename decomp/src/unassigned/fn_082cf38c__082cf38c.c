/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cf38c — S705 CM4 image, flash 0x082CF38C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cf38c__082cf38c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   strb r3, [r0, #0xf]
 *   ldrb.w r3, [sp, #8]
 *   strb r3, [r0, #0x10]
 *   movs r4, #2
 *   movs r3, #0
 *   strb r4, [r0, #0xc]
 *   strb r1, [r0, #0xd]
 *   strb r2, [r0, #0xe]
 *   strb r3, [r0, #0x11]
 *   strb r3, [r0, #0x12]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cf38c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t sp_8;
    uint32_t r4;
    uint32_t r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)a3;
    r3 = sp_8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint8_t)r3;
    r4 = 2;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x11) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x12) = (uint8_t)r3;
    return a0;
}
