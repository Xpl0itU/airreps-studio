/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820394c — S705 CM4 image, flash 0x0820394C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820394c__0820394c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08302348
 *   movs r1, #1
 *   mov r0, r1
 *   bl ext_08200dc0
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_081fcdec
 *   .word 0x060633a3  @ pool +0x20
 *   .word 0x083309f8  @ pool +0x24
 *   .word 0x8801000e  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcdec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820394c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060633a3;
    uint32_t r0 = 0x083309f8;
    uint32_t r2 = 0;
    uint32_t r3 = a3;
    (void)ext_08302348(r0, r1, r2, r3);
    r1 = 1;
    r0 = r1;
    (void)ext_08200dc0(r0, r1, r2, r3);
    r0 = 0x8801000e;
    return ext_081fcdec(r0, r1, r2, r3);
}
