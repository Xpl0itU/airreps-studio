/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08203530 — S705 CM4 image, flash 0x08203530, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08203530__08203530.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x1c]
 *   bl ext_081fcb00
 *   subs r4, r0, #0
 *   it ne
 *   movne r4, #1
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x8801000c  @ pool +0x20
 *   .word 0x060630aa  @ pool +0x24
 *   .word 0x083309f8  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203530(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fcb00(0x8801000c, a1, a2, a3);
    uint32_t r4 = (r0 != 0) ? 1 : 0;
    uint32_t r1 = 0x060630aa;
    r0 = 0x083309f8;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
