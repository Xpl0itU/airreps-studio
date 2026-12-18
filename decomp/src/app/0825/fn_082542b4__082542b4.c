/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082542b4 — S705 CM4 image, flash 0x082542B4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082542b4__082542b4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldrb r2, [r4, #2]
 *   cbnz r2, .L82542ce_082542b4
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x18]
 *   bl ext_08302348
 *   ldrb r0, [r4, #1]
 *   bl ext_083024e8
 *   movs r3, #1
 *   strb r3, [r4, #2]
 *   .L82542ce_082542b4:
 *   pop {r4, pc}
 *   .word 0x1423ad08  @ pool +0x1c
 *   .word 0x060b35fe  @ pool +0x20
 *   .word 0x08330d40  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083024e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082542b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4;
    r4 = 0x1423ad08;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    if (r2 == 0) {
        r1 = 0x060b35fe;
        r0 = 0x08330d40;
        r0 = ext_08302348(r0, r1, r2, r3);
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1);
        r0 = ext_083024e8(r0, r1, r2, r3);
        r3 = 1;
        *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint8_t)r3;
    }
    return r0;
}
