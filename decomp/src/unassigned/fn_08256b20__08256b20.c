/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08256b20 — S605 CM4 image, flash 0x08256B20, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08256b20__08256b20.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081fec00
 *   cbz r0, .L8256b34_08256b20
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_082569b4
 *   .L8256b34_08256b20:
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08256aa8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fec00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082569b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256aa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08256b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    r4 = r0;
    r0 = ext_081fec00(r0, r1, r2, r3);
    if (r0 == 0) {
        r0 = r4;
        return ext_08256aa8(r0, r1, r2, r3);
    }
    r0 = r4;
    return ext_082569b4(r0, r1, r2, r3);
}
