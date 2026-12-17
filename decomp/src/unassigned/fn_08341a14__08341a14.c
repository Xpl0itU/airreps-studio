/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08341a14 — S605 CM4 image, flash 0x08341A14, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08341a14__08341a14.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   ldr r0, [pc, #4]
 *   bl ext_083627ac
 *   pop {r3, pc}
 *   .word 0x01020001  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083627ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08341a14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 0x01020001u;
    return ext_083627ac(r0, r1, a2, a3);
}
