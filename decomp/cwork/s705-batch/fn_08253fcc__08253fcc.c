/*
 * fn_08253fcc — S705 CM4 image, flash 0x08253fcc, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   ldr r3, [pc, #0xc]
 *   movs r1, #0xe
 *   mov r0, r2
 *   strb r2, [r3, #8]
 *   b.w ext_082527c0
 *   .word 0x1423ad08  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082527c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253fcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0;
    r3 = 0x1423ad08;
    r1 = 0xe;
    r0 = r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r2;
    return ext_082527c0(r0, r1, r2, r3);
}
