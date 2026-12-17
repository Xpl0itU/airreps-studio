/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082943ac — S605 CM4 image, flash 0x082943AC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082943ac__082943ac.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08273694
 *   mov r2, r0
 *   cbz r0, .L82943c4_082943ac
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [r3]
 *   pop.w {r3, lr}
 *   b.w ext_082802ca
 *   .L82943c4_082943ac:
 *   pop {r3, pc}
 *   .word 0x14241438  @ pool +0x1c
 *   .word 0x082934c1  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273694(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082802ca(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082943ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08273694(a0, a1, a2, a3);
    uint32_t r2 = r0;
    if (r0 == 0u) {
        return r0;
    }
    uint32_t r3 = 0x14241438u;
    uint32_t r1 = 0x082934c1u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    return ext_082802ca(r0, r1, r2, a3);
}
