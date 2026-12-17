/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08243640 — S605 CM4 image, flash 0x08243640, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08243640__08243640.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08243ccc
 *   cbnz r0, .L8243656_08243640
 *   ldr r3, [pc, #0xc]
 *   movs r0, #1
 *   strh r0, [r3]
 *   pop.w {r3, lr}
 *   b.w ext_08243510
 *   .L8243656_08243640:
 *   pop {r3, pc}
 *   .word 0x1423a836  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08243510(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243ccc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08243640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3;
    r0 = ext_08243ccc(a0, a1, a2, a3);
    if (r0 != 0) {
        return r0;
    }
    r3 = 0x1423a836;
    r0 = 1;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r0;
    return ext_08243510(r0, a1, a2, r3);
}
