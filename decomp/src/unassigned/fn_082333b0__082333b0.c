/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082333b0 — S705 CM4 image, flash 0x082333B0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082333b0__082333b0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [r4]
 *   cbz r0, .L82333c8_082333b0
 *   bl ext_081e2a10
 *   ldr r3, [pc, #0x10]
 *   ldrb r0, [r3]
 *   bl ext_081e2810
 *   movs r3, #0
 *   str r3, [r4]
 *   .L82333c8_082333b0:
 *   pop {r4, pc}
 *   .word 0x142358c8  @ pool +0x1c
 *   .word 0x142358cc  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2a10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082333b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142358c8;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r4;
    if (r0 == 0)
        goto L82333c8_082333b0;
    r0 = ext_081e2a10(r0, a1, a2, a3);
    uint32_t r3 = 0x142358cc;
    r0 = *(uint8_t *)(uintptr_t)r3;
    r0 = ext_081e2810(r0, a1, a2, a3);
    r3 = 0;
    *(uint32_t *)(uintptr_t)r4 = r3;
L82333c8_082333b0:
    return r0;
}
