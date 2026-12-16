/*
 * fn_082ab872 — S705 CM4 image, flash 0x082ab872, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #2
 *   adds r0, #0xc
 *   bl ext_08301408
 *   cbz r0, .L82ab88a_082ab872
 *   movs r3, #0xc
 *   strh r3, [r0]
 *   movs r2, #0
 *   movs r3, #0xe
 *   strb r3, [r0, #4]
 *   strb r2, [r0, #8]
 * .L82ab88a_082ab872:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ab872(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301408(a0 + 0xc, 2, a2, a3);
    if (r0 != 0) {
        uint32_t r3 = 0xc;
        *(uint16_t *)(uintptr_t)r0 = (uint16_t)r3;
        uint32_t r2 = 0;
        r3 = 0xe;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint8_t)r3;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 8) = (uint8_t)r2;
    }
    return r0;
}
