/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08245dc8 — S605 CM4 image, flash 0x08245DC8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08245dc8__08245dc8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0820ef7c
 *   mov r3, r0
 *   cbz r4, .L8245dde_08245dc8
 *   cmp r0, #3
 *   ite ls
 *   movls r3, #0
 *   movhi r3, #1
 *   strb r3, [r4]
 *   .L8245dde_08245dc8:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820ef7c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08245dc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3;
    uint32_t r4;

    r4 = a0;
    r0 = ext_0820ef7c(a0, a1, a2, a3);
    r3 = r0;
    if (r4 != 0) {
        if (r0 <= 3) {
            r3 = 0;
        } else {
            r3 = 1;
        }
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    }
    return r0;
}
