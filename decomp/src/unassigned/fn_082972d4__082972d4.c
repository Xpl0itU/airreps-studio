/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082972d4 — S605 CM4 image, flash 0x082972D4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082972d4__082972d4.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   push {r3, lr}
 *   beq .L82972e8_082972d4
 *   cmp r0, #2
 *   beq .L82972ec_082972d4
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x59
 *   bl ext_082661ac
 *   .L82972e8_082972d4:
 *   ldr r0, [pc, #0xc]
 *   .L82972ea_082972d4:
 *   pop {r3, pc}
 *   .L82972ec_082972d4:
 *   ldr r0, [pc, #0xc]
 *   b .L82972ea_082972d4
 *   .word 0x0832a768  @ pool +0x1c
 *   .word 0x0832a699  @ pool +0x20
 *   .word 0x1420868c  @ pool +0x24
 *   .word 0x14208698  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082972d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 1u) {
        return 0x1420868cu;
    }
    if (a0 == 2u) {
        return 0x14208698u;
    }
    (void)ext_082661ac(0x0832a699u, 0x0832a768u, 0x59u, a3);
    return 0x1420868cu;
}
