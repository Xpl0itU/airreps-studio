/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082b3ea8 — S705 CM4 image, flash 0x082B3EA8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b3ea8__082b3ea8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r2, r4, [r0, #0x1c]
 *   ldrb r3, [r0, #9]
 *   subs r1, r2, r1
 *   ldrb r2, [r0]
 *   ldr r0, [r0, #0x24]
 *   subs r3, #1
 *   mla.w r3, r4, r3, r1
 *   subs r2, #1
 *   mla.w r0, r0, r2, r3
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b3ea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 9);
    uint32_t r1 = r2 - a1;
    r2 = *(uint8_t *)(uintptr_t)a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24);
    r3 = r3 - 1;
    r3 = r4 * r3 + r1;
    r2 = r2 - 1;
    r0 = r0 * r2 + r3;
    return r0;
}
