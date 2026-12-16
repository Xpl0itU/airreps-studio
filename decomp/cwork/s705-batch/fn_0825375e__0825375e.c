/*
 * fn_0825375e — S705 CM4 image, flash 0x0825375e, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r0, r1, r2, lr}
 * movs r3, #0xff
 * add.w r0, sp, #7
 * strb.w r3, [sp, #7]
 * bl ext_08253f44
 * ldrb.w r0, [sp, #7]
 * add sp, #0xc
 * ldr.w pc, [sp], #4
 * mov r2, r1
 * movw.w r1, #0xffff
 * b.w ext_08253580
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253580(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253f44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825375e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t slot = 0;
    uint32_t r3 = 0xff;
    uint32_t r0 = (uint32_t)(uintptr_t)&slot;
    slot = (uint8_t)r3;
    (void)ext_08253f44(r0, a1, a2, a3);
    r0 = slot;
    return r0;
    uint32_t r2 = a1;
    uint32_t r1 = 0xffff;
    return ext_08253580(r0, r1, r2, a3);
}
