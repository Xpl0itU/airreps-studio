/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08263f98 — S605 CM4 image, flash 0x08263F98, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08263f98__08263f98.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   cbnz r3, .L8263fa8_08263f98
 *   ldr r1, [pc, #8]
 *   movs r2, #6
 *   bl ext_08305718
 *   .L8263fa8_08263f98:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14240000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08263f98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = r0;
    r0 = r1;
    if (r3 != 0) {
        goto L8263fa8_08263f98;
    }
    r1 = 0x14240000u;
    r2 = 6;
    r0 = ext_08305718(r0, r1, r2, r3);
L8263fa8_08263f98:
    r0 = 0;
    return r0;
}
