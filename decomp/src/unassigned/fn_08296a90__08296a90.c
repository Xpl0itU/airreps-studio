/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08296a90 — S605 CM4 image, flash 0x08296A90, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08296a90__08296a90.c.
 *
 * Original disassembly:
 *   mov.w r3, #-0x50000000
 *   push {r4, lr}
 *   movs r4, #0
 *   str.w r4, [r3, #0x10c]
 *   bl ext_081fdc56
 *   ldr r3, [pc, #4]
 *   str.w r4, [r3, #0x1dc]
 *   pop {r4, pc}
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdc56(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08296a90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)0xb0000000 + 0x10c) = r4;
    r0 = ext_081fdc56(a0, a1, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)0xb0010000 + 0x1dc) = r4;
    return r0;
}
