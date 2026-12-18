/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08221a10 — S865 CM4 image, flash 0x08221A10, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08221a10__08221a10.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #2
 *   bl ext_0821e638
 *   ldr r1, [sp, #4]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #6
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_08309de0
 *   .word 0x14234848  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08221a10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t saved = a0; /* str r0, [sp, #4] — sp-relative local slot */
    uint32_t r1 = a0;
    uint32_t r0;
    uint32_t r2;

    (void)ext_0821e638(2, r1, a2, a3);
    r1 = saved; /* ldr r1, [sp, #4] */
    r0 = 0x14234848u; /* ldr r0, [pc, #0xc] — literal pool value */
    r2 = 6;
    return ext_08309de0(r0, r1, r2, a3);
}
