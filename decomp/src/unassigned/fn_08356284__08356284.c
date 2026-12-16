/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356284 — S705 CM4 image, flash 0x08356284, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356284__08356284.c.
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
 *   .word 0x142457cc  @ pool +0x20
 *   .word 0xb0010000  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0x142457cc;
    a2 = 0;
    a1 = *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xc);
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xb) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xc) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x16) = (uint8_t)a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0xe) = (uint16_t)a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x10) = a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0x18) = (uint16_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xd) = (uint8_t)a1;
    a3 = 0xb0010000;
    a2 = 7;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x19c) = (uint8_t)a2;
    return a0;
}
