/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e47e0 — S605 CM4 image, flash 0x082E47E0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e47e0__082e47e0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_083059d8
 *   ldr r3, [pc, #0x18]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bl ext_08304f68
 *   movs r2, #0
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   mov r0, r2
 *   b.w ext_081fde44
 *   .word 0x14208a95  @ pool +0x20
 *   .word 0x060d41ba  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08304f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083059d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e47e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_083059d8(a0, a1, a2, a3);
    uint32_t r3 = 0x14208a95u;
    uint32_t r2 = 1;
    uint32_t r1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0) = (uint8_t)r2;
    r0 = ext_08304f68(r0, a1, r2, r3);
    r2 = 0;
    r3 = a3;
    r1 = 0x060d41bau;
    r0 = 0;
    return ext_081fde44(r0, r1, r2, r3);
}
