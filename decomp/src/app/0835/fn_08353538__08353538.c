/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08353538 — S705 CM4 image, flash 0x08353538, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08353538__08353538.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_083534a4
 *   ldr r2, [pc, #0x10]
 *   movs r3, #0xff
 *   str r3, [r2, #0x1c]
 *   movs r3, #0
 *   str r3, [r2, #0x14]
 *   ldr r2, [pc, #8]
 *   str r3, [r2]
 *   str r3, [r2, #4]
 *   pop {r3, pc}
 *   .word 0x0402445c  @ pool +0x18
 *   .word 0xb0010700  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083534a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08353538(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_083534a4(a0, a1, a2, a3);
    a2 = 0x0402445c;
    a3 = 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x1c) = a3;
    a3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x14) = a3;
    a2 = 0xb0010700;
    *(uint32_t *)(uintptr_t)a2 = a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = a3;
    return a0;
}
