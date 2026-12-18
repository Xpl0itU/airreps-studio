/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08351584 — S705 CM4 image, flash 0x08351584, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08351584__08351584.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0835155a
 *   ldr.w r3, [r4, #0x130]
 *   ldrh r2, [r3]
 *   movs r3, #1
 *   lsl.w r0, r3, r0
 *   tst r2, r0
 *   ite ne
 *   movne r0, r3
 *   moveq r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835155a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08351584(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_0835155a(a0, a1, a2, a3);
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x130);
    a2 = *(uint16_t *)(uintptr_t)a3;
    a3 = 1;
    a0 = a3 << (a0 & 0xff);
    if ((a2 & a0) != 0) {
        a0 = a3;
    } else {
        a0 = 0;
    }
    return a0;
}
