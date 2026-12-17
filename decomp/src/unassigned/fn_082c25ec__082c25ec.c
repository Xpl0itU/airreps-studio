/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c25ec — S605 CM4 image, flash 0x082C25EC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c25ec__082c25ec.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r0, [r3]
 *   movw.w r1, #0x411
 *   add.w r0, r0, #0x334
 *   bl ext_082d0e9c
 *   cbz r0, .L82c2606_082c25ec
 *   bl ext_08305558
 *   movs r0, #2
 *   .L82c2606_082c25ec:
 *   pop {r3, pc}
 *   .word 0x142428c8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d0e9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c25ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    r0 = *(uint32_t *)(uintptr_t)0x142428c8u;
    r1 = 0x411;
    r0 = r0 + 0x334;
    r0 = ext_082d0e9c(r0, r1, a2, a3);
    if (r0 == 0)
        goto L82c2606_082c25ec;
    r0 = ext_08305558(r0, r1, a2, a3);
    r0 = 2;
L82c2606_082c25ec:
    return r0;
}
