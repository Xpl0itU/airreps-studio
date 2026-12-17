/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08240570 — S605 CM4 image, flash 0x08240570, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08240570__08240570.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   movs r0, #5
 *   bl ext_0823e070
 *   mov r4, r0
 *   mov r1, r0
 *   ldr r0, [pc, #0x10]
 *   bl ext_081e47d4
 *   cmp r4, r5
 *   ite ls
 *   movls r0, #0
 *   movhi r0, #1
 *   pop {r3, r4, r5, pc}
 *   .word 0x060a12be  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e47d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823e070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r0 = ext_0823e070(5, a1, a2, a3);
    uint32_t r4 = r0;
    r0 = 0x060a12be;
    r0 = ext_081e47d4(r0, r4, a2, a3);
    if (r4 <= r5) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
}
