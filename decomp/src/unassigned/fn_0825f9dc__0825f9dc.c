/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825f9dc — S705 CM4 image, flash 0x0825F9DC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825f9dc__0825f9dc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   push {r4, lr}
 *   movs r4, #0
 *   strb r4, [r3]
 *   bl ext_0825f8d0
 *   ldr r3, [pc, #0x14]
 *   ldrb r3, [r3]
 *   cbnz r3, .L825f9f6_0825f9dc
 *   pop.w {r4, lr}
 *   b.w ext_0825ed54
 *   .L825f9f6_0825f9dc:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423ffca  @ pool +0x20
 *   .word 0x14240010  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825ed54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f8d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825f9dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ffcau;
    uint32_t r4 = 0;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    uint32_t r0 = ext_0825f8d0(a0, a1, a2, a3);
    r3 = *(uint8_t *)(uintptr_t)0x14240010;
    if (r3 != 0) {
        goto L825f9f6_0825f9dc;
    }
    return ext_0825ed54(r0, a1, a2, a3);
L825f9f6_0825f9dc:
    return r4;
}
