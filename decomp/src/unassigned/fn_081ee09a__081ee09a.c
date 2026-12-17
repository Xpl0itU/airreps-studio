/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ee09a — S605 CM4 image, flash 0x081EE09A, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ee09a__081ee09a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81ee0b4_081ee09a
 *   cbnz r2, .L81ee0ae_081ee09a
 *   bl ext_081ecd78
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81ee0aa_081ee09a:
 *   uxtb r0, r0
 *   .L81ee0ac_081ee09a:
 *   pop {r3, pc}
 *   .L81ee0ae_081ee09a:
 *   bl ext_081ee058
 *   b .L81ee0aa_081ee09a
 *   .L81ee0b4_081ee09a:
 *   movs r0, #1
 *   b .L81ee0ac_081ee09a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecd78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ee058(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ee09a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 1;
    }
    if (a2 != 0) {
        uint32_t r0 = ext_081ee058(a0, a1, a2, a3);
        return r0 & 0xff;
    }
    uint32_t r0 = ext_081ecd78(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0 & 0xff;
}
