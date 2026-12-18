/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08359ed0 — S605 CM4 image, flash 0x08359ED0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08359ed0__08359ed0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   movs r2, #0
 *   ldrb r1, [r3, #0xc]
 *   strb r2, [r3, #0xb]
 *   strb r2, [r3, #0xc]
 *   strb r2, [r3, #0x16]
 *   strh r2, [r3, #0xe]
 *   str r2, [r3, #0x10]
 *   strh r2, [r3, #0x18]
 *   strb r1, [r3, #0xd]
 *   ldr r3, [pc, #0xc]
 *   movs r2, #7
 *   strb.w r2, [r3, #0x19c]
 *   bx lr
 *   .word 0x142457ac  @ pool +0x20
 *   .word 0xb0010000  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08359ed0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142457acu;
    uint32_t r2 = 0;
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc);

    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x16) = (uint8_t)r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0xe) = (uint16_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10) = r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = (uint16_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xd) = (uint8_t)r1;
    r3 = 0xb0010000u;
    r2 = 7;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x19c) = (uint8_t)r2;
    return a0;
}
