/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825d824 — S605 CM4 image, flash 0x0825D824, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825d824__0825d824.c.
 *
 * Original disassembly:
 *   cbz r0, .L825d82c_0825d824
 *   ldr r3, [pc, #0x10]
 *   str r0, [r3]
 *   bx lr
 *   .L825d82c_0825d824:
 *   ldr r1, [pc, #0xc]
 *   movs r2, #0x3a
 *   add.w r0, r1, #0x73
 *   b.w ext_082661f8
 *   .word 0x1423aeb0  @ pool +0x14
 *   .word 0x060bc466  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d824(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    if (r0 == 0) {
        r1 = 0x060bc466;
        r2 = 0x3a;
        r0 = r1 + 0x73;
        return ext_082661f8(r0, r1, r2, r3);
    }
    r3 = 0x1423aeb0;
    *(uint32_t *)(uintptr_t)r3 = r0;
    return r0;
}
