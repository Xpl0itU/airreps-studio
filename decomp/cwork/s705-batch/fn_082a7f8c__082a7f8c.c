/*
 * fn_082a7f8c — S705 CM4 image, flash 0x082a7f8c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r1
 *   adds r0, #0xe
 *   movs r1, #2
 *   bl ext_08301408
 *   cbz r0, .L82a7fa8_082a7f8c
 *   mov r3, r0
 *   movs r2, #0xc
 *   strh.w r2, [r3], #0xc
 *   strb r5, [r0, #0xc]
 *   strb r4, [r3, #1]
 *   .L82a7fa8_082a7f8c:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a7f8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = ext_08301408(a0 + 0xe, 2, a2, a3);
    if (r0 != 0) {
        uint32_t r3 = r0;
        uint32_t r2 = 0xc;
        *(uint16_t *)((uint8_t *)(uintptr_t)r3) = (uint16_t)r2;
        r3 += 0xc;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xc) = (uint8_t)r5;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)r4;
    }
    return r0;
}
