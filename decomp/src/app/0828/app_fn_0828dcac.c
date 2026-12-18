/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_0828dcac — S865 CM4 image, flash 0x0828DCAC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0828dcac__0828dcac.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082832d0
 *   uxth r1, r4
 *   movs r0, #0x19
 *   bl ext_0827b7fc
 *   pop.w {r4, lr}
 *   b.w ext_082832ec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827b7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0828dcac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0;

    (void)ext_082832d0(a0, a1, a2, a3);
    r0 = ext_0827b7fc(0x19, r4 & 0xffffu, a2, a3); /* uxth r1, r4; movs r0, #0x19 */
    return ext_082832ec(r0, r4 & 0xffffu, a2, a3);
}
