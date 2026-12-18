/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_mov_ldrd_adds_adc__08361208 — S865 CM4 image, flash 0x08361208, 18 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08361208__08361208.c.
 *
 * Original disassembly:
 *   mov r3, r1
 *   ldrd.w r0, r1, [r0]
 *   adds r0, r0, r3
 *   adc.w r1, r1, #0
 *   strd.w r0, r1, [r2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_mov_ldrd_adds_adc__08361208(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint64_t v = *(uint64_t *)(uintptr_t)a0;
    uint32_t r0 = (uint32_t)v;
    uint32_t r1 = (uint32_t)(v >> 32);
    uint64_t sum = (uint64_t)r0 + (uint64_t)r3;

    r0 = (uint32_t)sum;
    r1 = r1 + (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)a2 = r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = r1;
    return r0;
}
