/*
 * fn_0828755c — S705 CM4 image, flash 0x0828755c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cmp r2, r0
 *   beq .L828756a_0828755c
 *   strb r0, [r3]
 *   b.w ext_08281038
 * .L828756a_0828755c:
 *   bx lr
 *   .word 0x14241410  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281038(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828755c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241410U;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == a0) {
        return a0;
    }
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
    return ext_08281038(a0, a1, r2, r3);
}
