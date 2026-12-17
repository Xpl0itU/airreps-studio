/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082018e0 — S605 CM4 image, flash 0x082018E0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082018e0__082018e0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   strb r0, [r3]
 *   cbz r1, .L82018f4_082018e0
 *   ldr r2, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r3, #0
 *   movs r1, #1
 *   bl ext_08201cd4
 *   .L82018f4_082018e0:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14207045  @ pool +0x18
 *   .word 0x08200e91  @ pool +0x1c
 *   .word 0x88040001  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08201cd4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082018e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14207045;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3) = (uint8_t)a0;
    if (a1 != 0) {
        uint32_t r2 = 0x08200e91;
        uint32_t r0 = 0x88040001;
        r3 = 0;
        uint32_t r1 = 1;
        (void)ext_08201cd4(r0, r1, r2, r3);
    }
    return 0;
}
