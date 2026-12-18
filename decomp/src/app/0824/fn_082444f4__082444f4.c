/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082444f4 — S705 CM4 image, flash 0x082444F4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082444f4__082444f4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_082444c4
 *   cmp r0, #0
 *   ite eq
 *   moveq r4, #2
 *   movne r4, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060a2098  @ pool +0x20
 *   .word 0x08330db0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082444c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082444f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082444c4(a0, a1, a2, a3);
    uint32_t r4 = (r0 == 0) ? 2 : 0;
    uint32_t r1 = 0x060a2098u;
    r0 = 0x08330db0u;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return r4;
}
