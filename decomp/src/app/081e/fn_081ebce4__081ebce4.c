/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ebce4 — S605 CM4 image, flash 0x081EBCE4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ebce4__081ebce4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081e2ab0
 *   mov r3, r0
 *   cbz r0, .L81ebcfc_081ebce4
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08305298
 *   movs r0, #0
 *   .L81ebcfa_081ebce4:
 *   pop {r3, pc}
 *   .L81ebcfc_081ebce4:
 *   movs r0, #1
 *   b .L81ebcfa_081ebce4
 *   .word 0x08335320  @ pool +0x1c
 *   .word 0x06020628  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebce4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r0 = ext_081e2ab0(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) {
        goto L81ebcfc_081ebce4;
    }
    r0 = 0x08335320u;
    r1 = 0x06020628u;
    r2 = 1;
    r0 = ext_08305298(r0, r1, r2, r3);
    r0 = 0;
L81ebcfa_081ebce4:
    return r0;
L81ebcfc_081ebce4:
    r0 = 1;
    goto L81ebcfa_081ebce4;
}
