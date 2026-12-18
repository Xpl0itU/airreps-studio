/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08281a08 — S865 CM4 image, flash 0x08281A08, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08281a08__08281a08.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   ldr r1, [pc, #0x10]
 *   bl ext_08281ef2
 *   cbz r0, .L8281a1e_08281a08
 *   pop.w {r3, lr}
 *   movs r1, #0
 *   b.w ext_08281eba
 *   .L8281a1e_08281a08:
 *   pop {r3, pc}
 *   .word 0x08281ee9  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08281a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = 0x08281ee9u; /* ldr r1, [pc, #0x10] — literal pool value */
    uint32_t r0 = ext_08281ef2(a0, r1, r2, a3);

    if (r0 == 0) {
        goto L8281a1e_08281a08;
    }
    /* pop.w {r3, lr} then movs r1, #0 */
    return ext_08281eba(r0, 0, r2, a3);

L8281a1e_08281a08:
    return r0;
}
