/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825b5b4 — S705 CM4 image, flash 0x0825B5B4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825b5b4__0825b5b4.c.
 *
 * Original disassembly:
 *   cbz r0, .L825b5bc_0825b5b4
 *   ldr r3, [pc, #0x10]
 *   str r0, [r3]
 *   bx lr
 *   .L825b5bc_0825b5b4:
 *   ldr r1, [pc, #0xc]
 *   movs r2, #0xbd
 *   add.w r0, r1, #0x69
 *   b.w ext_08264098
 *   .word 0x1423aec8  @ pool +0x14
 *   .word 0x060ba05d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b5b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return ext_08264098(0x060ba0c6, 0x060ba05d, 0xbd, a3);
    }
    *(uint32_t *)(uintptr_t)0x1423aec8 = a0;
    return a0;
}
