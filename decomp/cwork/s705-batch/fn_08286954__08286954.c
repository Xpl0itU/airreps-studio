/*
 * fn_08286954 — S705 CM4 image, flash 0x08286954, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strh.w r3, [sp, #0x4a]
 *   movs r3, #0xff
 *   strb.w r3, [sp, #0x48]
 *   ldrb r3, [r7, #8]
 *   str r5, [sp, #0x44]
 *   strb.w r3, [sp, #0x49]
 *   b ext_08286870
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08286870(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint16_t sp_4a;
    uint8_t sp_48;
    uint8_t sp_49;
    uint32_t sp_44;
    uint32_t r3 = a3;
    uint32_t r5;
    uint32_t r7;
    sp_4a = (uint16_t)r3;
    r3 = 0xff;
    sp_48 = (uint8_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 8);
    sp_44 = r5;
    sp_49 = (uint8_t)r3;
    return ext_08286870(a0, a1, a2, r3);
}
