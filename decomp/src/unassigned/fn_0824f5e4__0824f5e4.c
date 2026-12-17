/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824f5e4 — S605 CM4 image, flash 0x0824F5E4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824f5e4__0824f5e4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #0x12
 *   movs r0, #1
 *   bl ext_08242100
 *   ldr r3, [pc, #0x14]
 *   ldrh r1, [r3]
 *   cbz r1, .L824f600_0824f5e4
 *   pop.w {r3, lr}
 *   movs r2, #0
 *   movs r0, #0xb
 *   b.w ext_08255078
 *   .L824f600_0824f5e4:
 *   pop {r3, pc}
 *   .word 0x1423ab00  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255078(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824f5e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r0 = a0; r1 = a1; r2 = a2; r3 = a3;
    r1 = 0x12;
    r0 = 1;
    r0 = ext_08242100(r0, r1, r2, r3);
    r3 = 0x1423ab00;
    r1 = *(uint16_t *)(uintptr_t)r3;
    if (r1 == 0) {
        return r0;
    }
    r2 = 0;
    r0 = 0xb;
    return ext_08255078(r0, r1, r2, r3);
}
