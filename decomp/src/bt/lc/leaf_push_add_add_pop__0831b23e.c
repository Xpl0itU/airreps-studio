/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_add_add_pop__0831b23e — S865 CM4 image, flash 0x0831B23E, 8 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0831b23e__0831b23e.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   add r7, sp, #0x3f8
 *   add r6, sp, #0x3fc
 *   pop {r0, r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_add_add_pop__0831b23e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r6;
    uint32_t r7;
    uint32_t sp = 0; /* stack pointer after push {r0-r7, lr}, not modelled */

    /* push {r0, r1, r2, r3, r4, r5, r6, r7, lr} keeps the entry registers */
    r7 = sp + 0x3f8;
    r6 = sp + 0x3fc;
    (void)r6;
    (void)r7;

    /* pop {r0, r1, r2, r3, r4, r5, r6, r7, pc} restores r0 and returns */
    return r0;
}
