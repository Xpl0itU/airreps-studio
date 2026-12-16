/*
 * fn_0825b184 — S705 CM4 image, flash 0x0825b184, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cbz r3, .L825b190_0825b184
 *   strb.w r0, [r3, #0x27]
 *   bx lr
 * .L825b190_0825b184:
 *   mov r3, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x1423aec4  @ pool +0x18
 *   .word 0x060b98f7  @ pool +0x1c
 *   .word 0x08330db0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec4;
    if (r3 != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x27) = (uint8_t)a0;
        return a0;
    }
    return ext_08302348(0x08330db0, 0x060b98f7, 1, a0);
}
