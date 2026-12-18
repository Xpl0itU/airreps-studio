/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823ea8c — S705 CM4 image, flash 0x0823EA8C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823ea8c__0823ea8c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   ldrb r1, [r4]
 *   bl ext_081e4794
 *   ldrb r3, [r4]
 *   cbnz r3, .L823eaa6_0823ea8c
 *   movs r0, #0x19
 *   bl ext_083024e8
 *   movs r3, #1
 *   strb r3, [r4]
 *   .L823eaa6_0823ea8c:
 *   pop {r4, pc}
 *   .word 0x1423a375  @ pool +0x1c
 *   .word 0x0609f866  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4794(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083024e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823ea8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a375u;
    uint32_t r0 = 0x0609f866u;
    uint32_t r1 = *(uint8_t *)(uintptr_t)r4;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r0 = ext_081e4794(r0, r1, r2, r3);
    r3 = *(uint8_t *)(uintptr_t)r4;
    if (r3 == 0) {
        r0 = 0x19;
        r0 = ext_083024e8(r0, r1, r2, r3);
        r3 = 1;
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    }
    return r0;
}
