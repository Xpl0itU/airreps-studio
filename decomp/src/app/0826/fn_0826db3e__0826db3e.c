/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0826db3e — S605 CM4 image, flash 0x0826DB3E, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826db3e__0826db3e.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #1
 *   mov r4, r1
 *   bl ext_0826db04
 *   cbz r0, .L826db54_0826db3e
 *   ldrh r1, [r0]
 *   ldr r3, [r0, #8]
 *   subs r4, r4, r1
 *   ldr.w r0, [r3, r4, lsl #2]
 *   .L826db54_0826db3e:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826db04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826db3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r3;
    uint32_t r4;

    (void)a2;
    r4 = a1;
    r0 = ext_0826db04(a0, a1, 1, a3);
    if (r0 == 0) {
        goto L826db54_0826db3e;
    }
    r1 = *(uint16_t *)(uintptr_t)r0;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r4 = r4 - r1;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + ((uintptr_t)r4 << 2));
L826db54_0826db3e:
    return r0;
}
