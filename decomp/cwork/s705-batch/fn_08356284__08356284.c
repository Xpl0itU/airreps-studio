/*
 * fn_08356284 — S705 CM4 image, flash 0x08356284, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   movs r2, #0
 *   ldrb r1, [r3, #0xc]
 *   strb r2, [r3, #0xb]
 *   strb r2, [r3, #0xc]
 *   strb r2, [r3, #0x16]
 *   strh r2, [r3, #0xe]
 *   str r2, [r3, #0x10]
 *   strh r2, [r3, #0x18]
 *   strb r1, [r3, #0xd]
 *   ldr r3, [pc, #0xc]
 *   movs r2, #7
 *   strb.w r2, [r3, #0x19c]
 *   bx lr
 *   .word 0x142457cc  @ pool +0x20
 *   .word 0xb0010000  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0x142457cc;
    a2 = 0;
    a1 = *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xc);
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xb) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xc) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x16) = (uint8_t)a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0xe) = (uint16_t)a2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x10) = a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0x18) = (uint16_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0xd) = (uint8_t)a1;
    a3 = 0xb0010000;
    a2 = 7;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x19c) = (uint8_t)a2;
    return a0;
}
