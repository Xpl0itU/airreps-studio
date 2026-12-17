/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082578b4 — S605 CM4 image, flash 0x082578B4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082578b4__082578b4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L82578cc_082578b4
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x18]
 *   ldrb r3, [r3]
 *   strb r3, [r0]
 *   movs r2, #1
 *   ldr r0, [pc, #0x14]
 *   bl ext_08305298
 *   movs r0, #0
 *   .L82578ca_082578b4:
 *   pop {r3, pc}
 *   .L82578cc_082578b4:
 *   movs r0, #1
 *   b .L82578ca_082578b4
 *   .word 0x1423ad20  @ pool +0x1c
 *   .word 0x060b6826  @ pool +0x20
 *   .word 0x08334f30  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082578b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r0 == 0) {
        r0 = 1;
        goto L82578ca_082578b4;
    }
    r3 = 0x1423ad20;
    r1 = 0x060b6826;
    r3 = *(uint8_t *)(uintptr_t)r3;
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    r2 = 1;
    r0 = 0x08334f30;
    r0 = ext_08305298(r0, r1, r2, r3);
    r0 = 0;
L82578ca_082578b4:
    return r0;
}
