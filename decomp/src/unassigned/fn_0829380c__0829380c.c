/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0829380c — S605 CM4 image, flash 0x0829380C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0829380c__0829380c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082937d4
 *   cbnz r0, .L8293824_0829380c
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3, #8]
 *   tst.w r3, #0xbf
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L8293822_0829380c:
 *   pop {r3, pc}
 *   .L8293824_0829380c:
 *   movs r0, #0
 *   b .L8293822_0829380c
 *   .word 0x14241438  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082937d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829380c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082937d4(a0, a1, a2, a3);
    if (r0 != 0u) {
        return 0u;
    }
    uint32_t r3 = 0x14241438u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    if ((r3 & 0xbfu) == 0u) {
        r0 = 1u;
    } else {
        r0 = 0u;
    }
    return r0;
}
