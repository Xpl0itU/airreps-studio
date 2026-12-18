/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08261b38 — S605 CM4 image, flash 0x08261B38, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08261b38__08261b38.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   push {r4, lr}
 *   movs r4, #0
 *   strb r4, [r3]
 *   bl ext_08261a2c
 *   ldr r3, [pc, #0x14]
 *   ldrb r3, [r3]
 *   cbnz r3, .L8261b52_08261b38
 *   pop.w {r4, lr}
 *   b.w ext_08260eb0
 *   .L8261b52_08261b38:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423ffaa  @ pool +0x20
 *   .word 0x1423fff0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08260eb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261a2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261b38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r0;
    uint32_t r4;
    r3 = 0x1423ffaau;
    r4 = 0;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    r0 = ext_08261a2c(a0, a1, a2, r3);
    r3 = 0x1423fff0u;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 != 0) {
        r0 = r4;
        return r0;
    }
    return ext_08260eb0(r0, a1, a2, r3);
}
