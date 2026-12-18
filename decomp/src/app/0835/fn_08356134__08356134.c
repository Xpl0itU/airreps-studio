/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356134 — S705 CM4 image, flash 0x08356134, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356134__08356134.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldrb.w r3, [r4, #0x30b]
 *   cbz r3, .L835614e_08356134
 *   ldrb.w r3, [r4, #0x154]
 *   cbz r3, .L835614e_08356134
 *   bl ext_0835eb70
 *   movs r3, #0
 *   strb.w r3, [r4, #0x30b]
 *   .L835614e_08356134:
 *   pop {r4, pc}
 *   .word 0x04025b98  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835eb70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356134(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x04025b98;
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x30b);
    if (a3 == 0) {
        return a0;
    }
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x154);
    if (a3 == 0) {
        return a0;
    }
    (void)ext_0835eb70(a0, a1, a2, a3);
    a3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x30b) = (uint8_t)a3;
    return a0;
}
