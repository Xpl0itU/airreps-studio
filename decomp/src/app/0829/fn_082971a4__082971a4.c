/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082971a4 — S605 CM4 image, flash 0x082971A4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082971a4__082971a4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_083059d8
 *   ldr r3, [pc, #0xc]
 *   ldr r4, [r3]
 *   bl ext_08304f68
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x04024b74  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08304f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083059d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082971a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_083059d8(a0, a1, a2, a3);
    uint32_t r3 = 0x04024b74u;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    (void)ext_08304f68(r0, a1, a2, r3);
    return r4;
}
