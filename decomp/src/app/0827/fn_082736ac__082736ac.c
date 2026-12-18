/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082736ac — S605 CM4 image, flash 0x082736AC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082736ac__082736ac.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082816a8
 *   cbz r4, .L82736be_082736ac
 *   mov r0, r4
 *   bl ext_08273694
 *   mov r4, r0
 *   .L82736be_082736ac:
 *   bl ext_082816c4
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273694(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082816a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082816c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082736ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_082816a8(a0, a1, a2, a3);
    if (r4 != 0) {
        r0 = ext_08273694(r4, a1, a2, a3);
        r4 = r0;
    }
    (void)ext_082816c4(r0, a1, a2, a3);
    return r4;
}
