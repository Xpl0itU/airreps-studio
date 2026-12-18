/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824837c — S705 CM4 image, flash 0x0824837C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824837c__0824837c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08249e48
 *   bl ext_08249fb8
 *   ldr r1, [pc, #0x14]
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   b.w ext_082276cc
 *   .word 0x060a61d1  @ pool +0x20
 *   .word 0x08330db0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082276cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824837c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08249e48(a0, a1, a2, a3);
    uint32_t r1;
    uint32_t r3;
    uint32_t r2;

    r0 = ext_08249fb8(r0, a1, a2, a3);
    r1 = 0x060a61d1;
    r3 = r0;
    r2 = 1;
    r0 = 0x08330db0;
    (void)ext_08302348(r0, r1, r2, r3);
    return ext_082276cc(r0, r1, r2, a3);
}
