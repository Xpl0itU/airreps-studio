/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825ee18 — S605 CM4 image, flash 0x0825EE18, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825ee18__0825ee18.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   movs r2, #0
 *   strb r2, [r3]
 *   bl ext_0825ed30
 *   pop.w {r3, lr}
 *   b.w ext_0825ede0
 *   .word 0x1423aef2  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825ed30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825ede0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825ee18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aef2;
    uint32_t r2 = 0;
    uint32_t r0;

    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r0 = ext_0825ed30(a0, a1, r2, r3);
    return ext_0825ede0(r0, a1, r2, a3);
}
