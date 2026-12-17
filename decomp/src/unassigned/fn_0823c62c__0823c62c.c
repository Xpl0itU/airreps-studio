/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823c62c — S605 CM4 image, flash 0x0823C62C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823c62c__0823c62c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r3, .L823c63e_0823c62c
 *   bl ext_081cf478
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0xff
 *   moveq r0, #0
 *   .L823c63c_0823c62c:
 *   pop {r3, pc}
 *   .L823c63e_0823c62c:
 *   movs r0, #0xfe
 *   b .L823c63c_0823c62c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf478(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823c62c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (a3 == 0) {
        goto L823c63e_0823c62c;
    }
    r0 = ext_081cf478(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 0xff;
    } else {
        r0 = 0;
    }
    goto L823c63c_0823c62c;
L823c63e_0823c62c:
    r0 = 0xfe;
L823c63c_0823c62c:
    return r0;
}
