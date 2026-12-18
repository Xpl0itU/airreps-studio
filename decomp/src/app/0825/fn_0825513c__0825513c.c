/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0825513c — S605 CM4 image, flash 0x0825513C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825513c__0825513c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08255718
 *   cbz r0, .L825514c_0825513c
 *   ldrh r3, [r0, #4]
 *   cbz r3, .L825514c_0825513c
 *   ldr r0, [r0]
 *   .L825514a_0825513c:
 *   pop {r3, pc}
 *   .L825514c_0825513c:
 *   mov.w r0, #-1
 *   b .L825514a_0825513c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825513c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08255718(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0xffffffff;
    }
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r3 == 0) {
        return 0xffffffff;
    }
    return *(uint32_t *)(uintptr_t)r0;
}
