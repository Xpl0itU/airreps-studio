/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825fe58 — S605 CM4 image, flash 0x0825FE58, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825fe58__0825fe58.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08305af8
 *   ldr r1, [pc, #0x10]
 *   pop.w {r3, lr}
 *   movs r2, #0xa2
 *   add.w r0, r1, #0x3e
 *   b.w ext_082661f8
 *   .word 0x060bf6b8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305af8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825fe58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r0;
    (void)ext_08305af8(a0, a1, a2, a3);
    r1 = 0x060bf6b8u;
    r0 = r1 + 0x3eu;
    return ext_082661f8(r0, r1, 0xa2u, a3);
}
