/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823a970 — S705 CM4 image, flash 0x0823A970, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823a970__0823a970.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   movs r0, #1
 *   b.w ext_0823a91a
 *   .word 0x0833106c  @ pool +0x18
 *   .word 0x0609cecd  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823a91a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823a970(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0833106cu;
    uint32_t r1 = 0x0609cecdu;
    uint32_t r2 = 0u;
    uint32_t r3 = a3;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = 1u;
    return ext_0823a91a(r0, r1, r2, r3);
}
