/*
 * fn_083484e0 — S705 CM4 image, flash 0x083484e0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r1, [r1]
 *   movw.w r3, #0x101
 *   add r1, r4
 *   strh.w r3, [r0, #0x64]
 *   ldr r3, [r1, #8]
 *   str r3, [r0, #0x68]
 *   movs r2, #0xa
 *   adds r1, #0xc
 *   adds r0, #0x6c
 *   bl ext_0833acd8
 *   b ext_08348422
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833acd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08348422(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083484e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r1 = *(uint16_t *)(uintptr_t)r1;
    r3 = 0x101;
    r1 += r4;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x64) = (uint16_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x68) = r3;
    r2 = 0xa;
    r1 += 0xc;
    r0 += 0x6c;
    r0 = ext_0833acd8(r0, r1, r2, r3);
    return ext_08348422(r0, r1, r2, r3);
}
