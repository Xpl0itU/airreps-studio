/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823f474 — S605 CM4 image, flash 0x0823F474, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823f474__0823f474.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081d0f1e
 *   cbz r0, .L823f48a_0823f474
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #0
 *   b.w ext_08305298
 *   .L823f48a_0823f474:
 *   pop {r3, pc}
 *   .word 0x060a0663  @ pool +0x18
 *   .word 0x083351b4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f1e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823f474(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d0f1e(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    uint32_t r1 = 0x060a0663;
    r0 = 0x083351b4;
    uint32_t r2 = 0;
    return ext_08305298(r0, r1, r2, a3);
}
