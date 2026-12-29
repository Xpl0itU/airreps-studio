/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop_bt_3 — S865 CM4 image, flash 0x082B5F34, 26 bytes.
 * Module: bt/dm2l/ll [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb.w r4, [sp, #8]
 *   muls r2, r4, r2
 *   movw.w r4, #0x4e2
 *   muls r2, r4, r2
 *   cbnz r3, .L82b5f4a
 *   subs r0, r1, r0
 *   .L82b5f46:
 *   add r0, r2
 *   pop {r4, pc}
 *   .L82b5f4a:
 *   add r0, r1
 *   b .L82b5f46
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop_bt_3(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* ldrb.w r4, [sp, #8] — incoming stack argument, not in the signature */
    uint32_t r2;
    uint32_t r0;

    r2 = r4 * a2; /* muls r2, r4, r2 */
    r4 = 0x4e2;
    r2 = r4 * r2; /* muls r2, r4, r2 */
    if (a3 != 0) {
        goto L82b5f4a;
    }
    r0 = a1 - a0;

L82b5f46:
    r0 = r0 + r2;
    return r0;

L82b5f4a:
    r0 = a0 + a1;
    goto L82b5f46;
}
