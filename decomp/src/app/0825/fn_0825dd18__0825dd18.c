/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825dd18 — S705 CM4 image, flash 0x0825DD18, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825dd18__0825dd18.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082630fc
 *   bl ext_082637e4
 *   mov.w r1, #0x12c
 *   movs r0, #3
 *   bl ext_08301af8
 *   pop.w {r3, lr}
 *   b.w ext_08248bc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08248bc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082630fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082637e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301af8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825dd18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082630fc(a0, a1, a2, a3);
    r0 = ext_082637e4(r0, a1, a2, a3);
    r0 = ext_08301af8(3, 0x12c, a2, a3);
    return ext_08248bc0(r0, 0x12c, a2, a3);
}
