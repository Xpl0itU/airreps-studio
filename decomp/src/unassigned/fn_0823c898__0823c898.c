/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823c898 — S605 CM4 image, flash 0x0823C898, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823c898__0823c898.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #0x40
 *   mov r4, r0
 *   bl ext_0823d6ac
 *   movs r1, #0x40
 *   adds r0, r4, r1
 *   bl ext_0823d6ac
 *   movs r3, #0x40
 *   str.w r3, [r4, #0x80]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823d6ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823c898(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0823d6ac(a0, 0x40, a2, a3);
    r0 = ext_0823d6ac(r4 + 0x40, 0x40, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x80) = 0x40;
    return r0;
}
