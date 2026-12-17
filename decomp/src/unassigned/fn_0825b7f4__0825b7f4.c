/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825b7f4 — S605 CM4 image, flash 0x0825B7F4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825b7f4__0825b7f4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825b450
 *   ldr r3, [pc, #0x14]
 *   cmp r0, #2
 *   itete hi
 *   movhi r2, #0
 *   movls r2, #1
 *   strbhi r2, [r3]
 *   strbls r2, [r3]
 *   it ls
 *   strbls r0, [r3, #1]
 *   pop {r3, pc}
 *   .word 0x1423ae08  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b450(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b7f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0825b450(a0, a1, a2, a3);
    uint32_t r3 = 0x1423ae08;
    uint32_t r2 = (r0 > 2) ? 0 : 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3) = (uint8_t)r2;
    if (r0 <= 2) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)r0;
    }
    return r0;
}
