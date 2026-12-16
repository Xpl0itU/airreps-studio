/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ebca4 — S705 CM4 image, flash 0x081EBCA4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ebca4__081ebca4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081e2a70
 *   mov r3, r0
 *   cbz r0, .L81ebcbc_081ebca4
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   movs r0, #0
 *   .L81ebcba_081ebca4:
 *   pop {r3, pc}
 *   .L81ebcbc_081ebca4:
 *   movs r0, #1
 *   b .L81ebcba_081ebca4
 *   .word 0x08331184  @ pool +0x1c
 *   .word 0x060205c4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2a70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebca4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = ext_081e2a70(a0, a1, a2, a3);
    if (r3 != 0) {
        (void)ext_08302348(0x08331184, 0x060205c4, 1, r3);
        return 0;
    }
    return 1;
}
