/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_0820e492 — S865 CM4 image, flash 0x0820E492, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0820e492__0820e492.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   str r0, [sp, #4]
 *   bl ext_08309830
 *   ldr r2, [sp, #4]
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_0820e48e
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820e492(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t saved = a0; /* str r0, [sp, #4] — sp-relative local slot */
    uint32_t r0 = ext_08309830(a0, a1, a2, a3);
    uint32_t r4 = r0;
    uint32_t r2 = saved;

    (void)ext_0820e48e(r0, 0, r2, a3);
    return r4;
}
