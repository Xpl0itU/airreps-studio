/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082a0a58 — S605 CM4 image, flash 0x082A0A58, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082a0a58__082a0a58.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   ldrb r2, [r3, #0x18]
 *   ldr r3, [pc, #8]
 *   strb r2, [r3, #0x14]
 *   bl ext_08305558
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14241f00  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a0a58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    r3 = r3 + a0;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    r3 = 0x14241f00;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = (uint8_t)r2;
    (void)ext_08305558(a0, a1, r2, r3);
    return 0;
}
