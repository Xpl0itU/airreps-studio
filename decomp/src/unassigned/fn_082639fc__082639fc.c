/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082639fc — S605 CM4 image, flash 0x082639FC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082639fc__082639fc.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   mov r0, r2
 *   cbnz r1, .L8263a12_082639fc
 *   cbz r3, .L8263a0e_082639fc
 *   ldr r1, [pc, #0x10]
 *   movs r2, #4
 *   bl ext_08305718
 *   .L8263a0e_082639fc:
 *   movs r0, #4
 *   b .L8263a14_082639fc
 *   .L8263a12_082639fc:
 *   movs r0, #0
 *   .L8263a14_082639fc:
 *   pop {r3, pc}
 *   .word 0x142082b8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082639fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = r0;
    r0 = r2;
    if (r1 != 0) {
        goto L8263a12_082639fc;
    }
    if (r3 == 0) {
        goto L8263a0e_082639fc;
    }
    r1 = 0x142082b8u;
    r2 = 4;
    r0 = ext_08305718(r0, r1, r2, r3);
L8263a0e_082639fc:
    r0 = 4;
    goto L8263a14_082639fc;
L8263a12_082639fc:
    r0 = 0;
L8263a14_082639fc:
    return r0;
}
