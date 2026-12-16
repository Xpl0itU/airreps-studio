/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08295174 — S705 CM4 image, flash 0x08295174, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08295174__08295174.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   push {r3, lr}
 *   beq .L8295188_08295174
 *   cmp r0, #2
 *   beq .L829518c_08295174
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x59
 *   bl ext_0826404c
 *   .L8295188_08295174:
 *   ldr r0, [pc, #0xc]
 *   .L829518a_08295174:
 *   pop {r3, pc}
 *   .L829518c_08295174:
 *   ldr r0, [pc, #0xc]
 *   b .L829518a_08295174
 *   .word 0x0832684c  @ pool +0x1c
 *   .word 0x0832677d  @ pool +0x20
 *   .word 0x14208c8c  @ pool +0x24
 *   .word 0x14208c98  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295174(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 == 1) {
        goto L8295188_08295174;
    }
    if (a0 == 2) {
        goto L829518c_08295174;
    }
    (void)ext_0826404c(0x0832677d, 0x0832684c, 0x59, a3);
L8295188_08295174:
    r0 = 0x14208c8cu;
L829518a_08295174:
    return r0;
L829518c_08295174:
    r0 = 0x14208c98u;
    goto L829518a_08295174;
}
