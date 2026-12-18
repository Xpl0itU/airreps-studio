/*
 * fn_081e8bcc — S705 CM4 image, flash 0x081E8BCC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r4, #0x1c
 *   mla.w r0, r4, r0, r3
 *   ldr r3, [r0, #0x14]
 *   movs r0, #0xc
 *   mla.w r1, r0, r1, r3
 *   ldrh r3, [r1, #2]
 *   add r2, r3
 *   strh r2, [r1, #2]
 *   pop {r4, pc}
 *   .word 0x142306f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r4 = 0;
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;

    r3 = 0x142306f8u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r4 = 0x1c;
    r0 = r4 * a0 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r0 = 0xc;
    r1 = r0 * a1 + r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 2);
    r2 = a2 + r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 2) = (uint16_t)r2;
    return r0;
}
