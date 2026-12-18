/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__0822e704 — S865 CM4 image, flash 0x0822E704, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0822e704__0822e704.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r2, r0, #1
 *   movs r4, #0xa
 *   movs r0, #0
 *   .L822e70c_0822e704:
 *   ldrb.w r3, [r2, #1]!
 *   subs r3, #0x30
 *   uxtb r1, r3
 *   cmp r1, #9
 *   bls .L822e71a_0822e704
 *   pop {r4, pc}
 *   .L822e71a_0822e704:
 *   mla.w r0, r4, r0, r3
 *   b .L822e70c_0822e704
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0822e704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - 1;
    uint32_t r4 = 0xa;
    uint32_t r0 = 0;
    uint32_t r3;
    uint32_t r1;

L822e70c_0822e704:
    r2 = r2 + 1; /* ldrb.w r3, [r2, #1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    r3 = r3 - 0x30;
    r1 = r3 & 0xffu; /* uxtb r1, r3 */
    if (r1 <= 9) {
        goto L822e71a_0822e704;
    }
    return r0;

L822e71a_0822e704:
    r0 = r4 * r0 + r3; /* mla.w r0, r4, r0, r3 */
    goto L822e70c_0822e704;
}
