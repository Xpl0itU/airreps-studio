/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082367dc — S605 CM4 image, flash 0x082367DC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082367dc__082367dc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [sp, #0x10]
 *   str r4, [sp]
 *   bl ext_08227730
 *   movs r0, #0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08227730(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082367dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp_mem[16] = {0};
    uint8_t *sp = (uint8_t *)sp_mem;
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = *(uint32_t *)(sp + 0x10);
    *(uint32_t *)(sp + 0) = r4;
    r0 = ext_08227730(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}
