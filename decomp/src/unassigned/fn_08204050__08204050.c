/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08204050 — S605 CM4 image, flash 0x08204050, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08204050__08204050.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x1c]
 *   bl ext_081fd620
 *   subs r4, r0, #0
 *   it ne
 *   movne r4, #1
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08305298
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x8801000c  @ pool +0x20
 *   .word 0x0606388d  @ pool +0x24
 *   .word 0x08334b78  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08204050(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;

    r0 = 0x8801000c;
    r0 = ext_081fd620(r0, r1, r2, r3);
    r4 = r0 - 0;
    if (r0 != 0) {
        r4 = 1;
    }
    r1 = 0x0606388d;
    r0 = 0x08334b78;
    r3 = r4;
    r2 = 1;
    (void)ext_08305298(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
