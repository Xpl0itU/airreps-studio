/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0825fef0 — S605 CM4 image, flash 0x0825FEF0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825fef0__0825fef0.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   push {r3, lr}
 *   mov r1, r0
 *   mov r0, r3
 *   bl ext_082661ac
 *   .L825fefc_0825fef0:
 *   b .L825fefc_0825fef0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825fef0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    r2 = a1;
    r1 = a0;
    r0 = a3;
    (void)ext_082661ac(r0, r1, r2, a3);
L825fefc_0825fef0:
    goto L825fefc_0825fef0;
}
