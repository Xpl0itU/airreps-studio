/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08259be0 — S605 CM4 image, flash 0x08259BE0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08259be0__08259be0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0825d2a4
 *   cbz r0, .L8259bfa_08259be0
 *   subs r4, r0, #2
 *   it ne
 *   movne r4, #1
 *   .L8259bee_08259be0:
 *   bl ext_0825d294
 *   orr.w r0, r0, r4, lsl #4
 *   uxtb r0, r0
 *   pop {r4, pc}
 *   .L8259bfa_08259be0:
 *   movs r4, #2
 *   b .L8259bee_08259be0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825d294(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d2a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08259be0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    r0 = ext_0825d2a4(r0, r1, r2, r3);
    if (r0 == 0) {
        goto L8259bfa_08259be0;
    }
    r4 = r0 - 2;
    if (r4 != 0) {
        r4 = 1;
    }
L8259bee_08259be0:
    r0 = ext_0825d294(r0, r1, r2, r3);
    r0 = r0 | (r4 << 4);
    r0 = r0 & 0xff;
    return r0;
L8259bfa_08259be0:
    r4 = 2;
    goto L8259bee_08259be0;
}
