/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825af04 — S605 CM4 image, flash 0x0825AF04, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825af04__0825af04.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   cbz r0, .L825af14_0825af04
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   movs r2, #7
 *   adds r0, #0x11
 *   b.w ext_08305718
 *   .L825af14_0825af04:
 *   bx lr
 *   .word 0x1423ae04  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825af04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = r0;
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = 0x1423ae04u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = 7;
    r0 = r0 + 0x11u;
    return ext_08305718(r0, r1, r2, r3);
}
