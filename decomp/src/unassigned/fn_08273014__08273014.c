/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08273014 — S605 CM4 image, flash 0x08273014, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08273014__08273014.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x1c]
 *   bl ext_081fcde4
 *   ldr r3, [pc, #0x18]
 *   ldrb.w r2, [r3, #0x15c]
 *   cbz r2, .L827302e_08273014
 *   ldrh.w r0, [r3, #0x136]
 *   .L827302c_08273014:
 *   pop {r3, pc}
 *   .L827302e_08273014:
 *   movs r0, #0x1f
 *   b .L827302c_08273014
 *   .word 0x0604864d  @ pool +0x20
 *   .word 0x0830b793  @ pool +0x24
 *   .word 0x14241014  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcde4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08273014(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x0604864du;
    uint32_t r0 = 0x0830b793u;
    (void)ext_081fcde4(r0, r1, r2, a3);
    uint32_t r3 = 0x14241014u;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x15c);
    if (r2 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x136);
    } else {
        r0 = 0x1f;
    }
    return r0;
}
