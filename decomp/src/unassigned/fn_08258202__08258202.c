/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08258202 — S705 CM4 image, flash 0x08258202, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08258202__08258202.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   push {r4, lr}
 *   mov r0, r1
 *   bl ext_0822a30c
 *   mov r4, r0
 *   bl ext_082581f0
 *   orr.w r0, r0, r4, lsl #4
 *   uxtb r0, r0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822a30c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082581f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258202(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r1 = 0;
    r0 = r1;
    r0 = ext_0822a30c(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082581f0(r0, r1, r2, r3);
    r0 = r0 | (r4 << 4);
    r0 = r0 & 0xff;
    return r0;
}
