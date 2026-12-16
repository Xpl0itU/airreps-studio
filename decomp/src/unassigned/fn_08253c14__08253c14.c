/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08253c14 — S705 CM4 image, flash 0x08253C14, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08253c14__08253c14.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   ldrb r3, [r3]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_08302348
 *   bl ext_08253990
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423acb8  @ pool +0x18
 *   .word 0x060b2cc1  @ pool +0x1c
 *   .word 0x08330d40  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253990(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253c14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423acb8;
    uint32_t r1 = 0x060b2cc1;
    r3 = *(uint8_t *)(uintptr_t)r3;
    uint32_t r0 = 0x08330d40;
    uint32_t r2 = 1;
    r0 = ext_08302348(r0, r1, r2, r3);
    (void)ext_08253990(r0, r1, r2, r3);
    return 0;
}
