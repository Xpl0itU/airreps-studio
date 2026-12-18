/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083320e0 — S705 CM4 image, flash 0x083320E0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083320e0__083320e0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   bl ext_08332092
 *   uxtb r3, r3
 *   bic.w r0, r0, #0xff
 *   orrs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08332092(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083320e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = r0;
    r0 = r1;
    r0 = ext_08332092(r0, r1, r2, r3);
    r3 = r3 & 0xffu;
    r0 = (r0 & ~0xffu) | r3;
    return r0;
}
