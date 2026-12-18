/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825d2b4 — S605 CM4 image, flash 0x0825D2B4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825d2b4__0825d2b4.c.
 *
 * Original disassembly:
 *   cbz r0, .L825d2bc_0825d2b4
 *   ldr r3, [pc, #0x10]
 *   str r0, [r3]
 *   bx lr
 *   .L825d2bc_0825d2b4:
 *   ldr r1, [pc, #0xc]
 *   movs r2, #0x3f
 *   add.w r0, r1, #0x74
 *   b.w ext_082661f8
 *   .word 0x1423aea0  @ pool +0x14
 *   .word 0x060bbaab  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d2b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L825d2bc_0825d2b4;
    }
    uint32_t r3 = 0x1423aea0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3) = a0;
    return a0;
L825d2bc_0825d2b4:
    {
        uint32_t r1 = 0x060bbaab;
        uint32_t r2 = 0x3f;
        uint32_t r0 = r1 + 0x74;
        return ext_082661f8(r0, r1, r2, a3);
    }
}
