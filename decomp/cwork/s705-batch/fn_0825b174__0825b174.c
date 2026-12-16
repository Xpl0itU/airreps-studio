/*
 * fn_0825b174 — S705 CM4 image, flash 0x0825b174, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L825b17e_0825b174
 *   ldrb.w r0, [r0, #0x27]
 * .L825b17e_0825b174:
 *   bx lr
 *   .word 0x1423aec4  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825b174(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x1423aec4;
    if (r0 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x27);
    }
    return r0;
}
