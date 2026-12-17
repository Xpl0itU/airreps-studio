/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833ba70 — S605 CM4 image, flash 0x0833BA70, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833ba70__0833ba70.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L833ba7e_0833ba70
 *   pop.w {r4, lr}
 *   b.w ext_0833afd2
 *   .L833ba7e_0833ba70:
 *   mov r2, r0
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   bl ext_0833bd74
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060a2060  @ pool +0x1c
 *   .word 0x08335400  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833afd2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833bd74(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833ba70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = r0;
    if (r0 == 0) {
        goto L833ba7e_0833ba70;
    }
    return ext_0833afd2(r0, r1, r2, r3);
L833ba7e_0833ba70:
    r2 = r0;
    r1 = 0x060a2060u;
    r0 = 0x08335400u;
    (void)ext_0833bd74(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
