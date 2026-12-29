/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop_app_6 — S865 CM4 image, flash 0x081E30BC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [sp, #8]
 *   subs r0, r3, r0
 *   cmp r0, r4
 *   beq .L81e30d0
 *   cmp r1, r2
 *   ite ls
 *   subls r0, r3, r2
 *   subhi r0, r1, r2
 *   .L81e30ce:
 *   pop {r4, pc}
 *   .L81e30d0:
 *   movs r0, #0
 *   b .L81e30ce
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop_app_6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* ldr r4, [sp, #8] — incoming stack argument, not in the signature */
    uint32_t r0 = a3 - a0;

    if (r0 == r4) {
        goto L81e30d0;
    }
    if (a1 <= a2) {
        r0 = a3 - a2;
    } else {
        r0 = a1 - a2;
    }
    goto L81e30ce;

L81e30d0:
    r0 = 0;

L81e30ce:
    return r0;
}
