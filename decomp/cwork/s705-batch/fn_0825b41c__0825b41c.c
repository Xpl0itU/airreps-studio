/*
 * fn_0825b41c — S705 CM4 image, flash 0x0825b41c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L825b426_0825b41c
 *   ldrb r0, [r3, #0xa]
 *   bx lr
 * .L825b426_0825b41c:
 *   movs r0, #0x22
 *   bx lr
 *   .word 0x1423aec8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825b41c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec8;
    if (r3 == 0) {
        return 0x22;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xa);
}
