/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823c5b0 — S605 CM4 image, flash 0x0823C5B0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823c5b0__0823c5b0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #1
 *   bl ext_0823c588
 *   ldr r0, [pc, #0x10]
 *   bl ext_0823c644
 *   ldr r3, [pc, #0x10]
 *   movs r2, #0
 *   strb r2, [r3]
 *   pop.w {r3, lr}
 *   b.w ext_0823badc
 *   .word 0x1423a064  @ pool +0x1c
 *   .word 0x1423a068  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823badc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c644(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823c5b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r0 = 1;
    (void)ext_0823c588(r0, r1, r2, r3);
    r0 = 0x1423a064;
    r0 = ext_0823c644(r0, r1, r2, r3);
    r3 = 0x1423a068;
    r2 = 0;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = a3;
    return ext_0823badc(r0, r1, r2, r3);
}
