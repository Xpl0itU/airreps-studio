/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823ad00 — S705 CM4 image, flash 0x0823AD00, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823ad00__0823ad00.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r3, .L823ad12_0823ad00
 *   bl ext_081cf478
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0xff
 *   moveq r0, #0
 *   .L823ad10_0823ad00:
 *   pop {r3, pc}
 *   .L823ad12_0823ad00:
 *   movs r0, #0xfe
 *   b .L823ad10_0823ad00
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf478(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823ad00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r3 == 0) {
        goto L823ad12_0823ad00;
    }
    r0 = ext_081cf478(r0, r1, r2, r3);
    if (r0 != 0) {
        r0 = 0xff;
    } else {
        r0 = 0;
    }
L823ad10_0823ad00:
    return r0;
L823ad12_0823ad00:
    r0 = 0xfe;
    goto L823ad10_0823ad00;
}
