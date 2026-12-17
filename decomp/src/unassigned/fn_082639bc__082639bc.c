/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082639bc — S605 CM4 image, flash 0x082639BC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082639bc__082639bc.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   mov r0, r2
 *   cbnz r1, .L82639d2_082639bc
 *   cbz r3, .L82639ce_082639bc
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0x64
 *   bl ext_08305718
 *   .L82639ce_082639bc:
 *   movs r0, #0x64
 *   b .L82639d4_082639bc
 *   .L82639d2_082639bc:
 *   movs r0, #0
 *   .L82639d4_082639bc:
 *   pop {r3, pc}
 *   .word 0x14208300  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082639bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = r0;
    r0 = r2;
    if (r1 != 0) {
        goto L82639d2_082639bc;
    }
    if (r3 == 0) {
        goto L82639ce_082639bc;
    }
    r1 = 0x14208300u;
    r2 = 0x64;
    r0 = ext_08305718(r0, r1, r2, r3);
L82639ce_082639bc:
    r0 = 0x64;
    goto L82639d4_082639bc;
L82639d2_082639bc:
    r0 = 0;
L82639d4_082639bc:
    return r0;
}
