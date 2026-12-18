/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820c16c — S705 CM4 image, flash 0x0820C16C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c16c__0820c16c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   str r0, [sp, #4]
 *   bl ext_08301578
 *   mov r4, r0
 *   cbz r0, .L820c180_0820c16c
 *   ldr r2, [sp, #4]
 *   movs r1, #0
 *   bl ext_0820c160
 *   .L820c180_0820c16c:
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c160(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c16c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = ext_08301578(a0, a1, a2, a3);
    if (r4 != 0) {
        (void)ext_0820c160(r4, 0, a0, a3);
    }
    return r4;
}
