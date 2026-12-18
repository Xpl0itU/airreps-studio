/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08200dc0 — S705 CM4 image, flash 0x08200DC0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08200dc0__08200dc0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   strb r0, [r3]
 *   cbz r1, .L8200dd4_08200dc0
 *   ldr r2, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r3, #0
 *   movs r1, #1
 *   bl ext_082011b4
 *   .L8200dd4_08200dc0:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14207045  @ pool +0x18
 *   .word 0x08200371  @ pool +0x1c
 *   .word 0x88040001  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082011b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08200dc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x14207045;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r0;
    if (r1 != 0) {
        r2 = 0x08200371;
        r0 = 0x88040001;
        r3 = 0;
        r1 = 1;
        r0 = ext_082011b4(r0, r1, r2, r3);
    }
L8200dd4_08200dc0:
    r0 = 0;
    return r0;
}
