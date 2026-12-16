/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d7664 — S705 CM4 image, flash 0x081D7664, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d7664__081d7664.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   str r0, [r3, #0x14]
 *   movs r3, #0
 *   mov r2, r0
 *   mov r1, r3
 *   movs r0, #0x10
 *   bl ext_081d9428
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1420a310  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d7664(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)0x1420a310 + 0x14) = a0;
    uint32_t r0 = ext_081d9428(0x10, 0, a0, 0);
    return 0;
}
