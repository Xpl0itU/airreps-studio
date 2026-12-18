/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825ef38 — S605 CM4 image, flash 0x0825EF38, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825ef38__0825ef38.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   cbnz r3, .L825ef48_0825ef38
 *   ldr r1, [pc, #8]
 *   movs r2, #2
 *   bl ext_08305718
 *   .L825ef48_0825ef38:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14207fa0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825ef38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = a1;
    uint32_t r1 = a1;
    uint32_t r2 = a2;

    if (r3 == 0) {
        r1 = 0x14207fa0;
        r2 = 2;
        (void)ext_08305718(r0, r1, r2, r3);
    }
    return 0;
}
