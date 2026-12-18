/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 7/7 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081da904 — S605 CM4 image, flash 0x081DA904, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s605-regen/fn_081da904__081da904.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81da90e_081da904
 *   cbz r1, .L81da90e_081da904
 *   cbz r2, .L81da90e_081da904
 *   cbnz r3, .L81da91e_081da904
 *   .L81da90e_081da904:
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08305668
 *   mvn.w r0, #1
 *   .L81da91c_081da904:
 *   pop {r3, pc}
 *   .L81da91e_081da904:
 *   movs r0, #0
 *   b .L81da91c_081da904
 *   .word 0x08335240
 *   .word 0x0600e5e6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305668(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da904(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0 || a3 == 0) {
        (void)ext_08305668(0x08335240u, 0x0600e5e6u, 0u, a3);
        return 0xfffffffeu;
    }
    return 0;
}
