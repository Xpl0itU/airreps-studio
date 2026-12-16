/*
 * fn_0825ebb0 — S705 CM4 image, flash 0x0825EBB0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3]
 *   cbz r3, .L825ebc0_0825ebb0
 *   strb r3, [r1]
 *   ldr r3, [pc, #0xc]
 *   ldrh r3, [r3]
 *   strh.w r3, [r1, #1]
 *   .L825ebc0_0825ebb0:
 *   movs r0, #0
 *   bx lr
 *   .word 0x1423ffcc  @ pool +0x14
 *   .word 0x1423ffec  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825ebb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x1423ffcc;
    if (r3 != 0) {
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)r3;
        r3 = *(uint16_t *)(uintptr_t)0x1423ffec;
        *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 1) = (uint16_t)r3;
    }
L825ebc0_0825ebb0:
    return 0;
}
