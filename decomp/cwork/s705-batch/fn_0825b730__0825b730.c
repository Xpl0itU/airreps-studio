/*
 * fn_0825b730 — S705 CM4 image, flash 0x0825b730, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L825b73a_0825b730
 *   ldrb r0, [r3, #0xd]
 *   bx lr
 *   .L825b73a_0825b730:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1423aed4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825b730(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aed4;
    if (r3 == 0) {
        return 1;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xd);
}
