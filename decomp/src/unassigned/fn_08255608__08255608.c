/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08255608 — S605 CM4 image, flash 0x08255608, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255608__08255608.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   ldrb r3, [r3]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_08305298
 *   bl ext_08255384
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423ac84  @ pool +0x18
 *   .word 0x060b4818  @ pool +0x1c
 *   .word 0x08334ec0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08255608(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x1423ac84;
    uint32_t r0 = ext_08305298(0x08334ec0, 0x060b4818, 1, r3);
    (void)ext_08255384(r0, 0x060b4818, 1, r3);
    return 0;
}
