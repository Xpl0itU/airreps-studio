/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b10f8 — S605 CM4 image, flash 0x082B10F8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b10f8__082b10f8.c.
 *
 * Original disassembly:
 *   cmp r0, #0x3f
 *   push {r4, lr}
 *   mov r4, r0
 *   bls .L82b110a_082b10f8
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0xd1
 *   bl ext_082661ac
 *   .L82b110a_082b10f8:
 *   ldr r0, [pc, #0x10]
 *   subs r4, #1
 *   add.w r0, r0, r4, lsl #3
 *   pop {r4, pc}
 *   .word 0x0832b8b3  @ pool +0x1c
 *   .word 0x0832a699  @ pool +0x20
 *   .word 0x0832b8d4  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b10f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 > 0x3f) {
        uint32_t r1 = 0x0832b8b3u;
        uint32_t r0 = 0x0832a699u;
        uint32_t r2 = 0xd1;
        (void)ext_082661ac(r0, r1, r2, a3);
    }
L82b110a_082b10f8:
    {
        uint32_t r0 = 0x0832b8d4u;
        r4 = r4 - 1;
        r0 = r0 + (r4 << 3);
        return r0;
    }
}
