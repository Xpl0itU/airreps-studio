/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08253fcc — S705 CM4 image, flash 0x08253FCC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08253fcc__08253fcc.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   ldr r3, [pc, #0xc]
 *   movs r1, #0xe
 *   mov r0, r2
 *   strb r2, [r3, #8]
 *   b.w ext_082527c0
 *   .word 0x1423ad08  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082527c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253fcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0;
    r3 = 0x1423ad08;
    r1 = 0xe;
    r0 = r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r2;
    return ext_082527c0(r0, r1, r2, r3);
}
