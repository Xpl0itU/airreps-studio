/*
 * fn_08356134 — S705 CM4 image, flash 0x08356134, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldrb.w r3, [r4, #0x30b]
 *   cbz r3, .L835614e_08356134
 *   ldrb.w r3, [r4, #0x154]
 *   cbz r3, .L835614e_08356134
 *   bl ext_0835eb70
 *   movs r3, #0
 *   strb.w r3, [r4, #0x30b]
 * .L835614e_08356134:
 *   pop {r4, pc}
 *   .word 0x04025b98  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835eb70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356134(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x04025b98;
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x30b);
    if (a3 == 0) {
        return a0;
    }
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x154);
    if (a3 == 0) {
        return a0;
    }
    (void)ext_0835eb70(a0, a1, a2, a3);
    a3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x30b) = (uint8_t)a3;
    return a0;
}
