/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826facc — S705 CM4 image, flash 0x0826FACC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826facc__0826facc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   movs r1, #0
 *   bl ext_0827dbfc
 *   cbz r0, .L826fade_0826facc
 *   str r4, [r0, #8]
 *   movs r0, #0
 *   .L826fadc_0826facc:
 *   pop {r4, pc}
 *   .L826fade_0826facc:
 *   ldr r0, [pc, #4]
 *   b .L826fadc_0826facc
 *   .word 0x03fffff1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827dbfc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826facc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_0827dbfc(a0, 0, a2, a3);
    if (r0 == 0) {
        return 0x03fffff1u;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r4;
    return 0;
}
