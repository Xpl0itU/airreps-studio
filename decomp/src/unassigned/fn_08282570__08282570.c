/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08282570 — S705 CM4 image, flash 0x08282570, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08282570__08282570.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #0
 *   bl ext_081fc2f0
 *   ldr r0, [pc, #8]
 *   pop {r3, pc}
 *   .word 0x0603a1e7  @ pool +0x10
 *   .word 0x08307943  @ pool +0x14
 *   .word 0x03fffff5  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08282570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0603a1e7;
    uint32_t r0 = 0x08307943;
    uint32_t r2 = 0;
    (void)ext_081fc2f0(r0, r1, r2, a3);
    r0 = 0x03fffff5;
    return r0;
}
