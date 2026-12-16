/*
 * fn_0822e6e4 — S705 CM4 image, flash 0x0822e6e4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r2, r0, #1
 *   movs r4, #0xa
 *   movs r0, #0
 * .L822e6ec_0822e6e4:
 *   ldrb.w r3, [r2, #1]!
 *   subs r3, #0x30
 *   uxtb r1, r3
 *   cmp r1, #9
 *   bls .L822e6fa_0822e6e4
 *   pop {r4, pc}
 * .L822e6fa_0822e6e4:
 *   mla.w r0, r4, r0, r3
 *   b .L822e6ec_0822e6e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0822e6e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - 1;
    uint32_t r4 = 0xa;
    uint32_t r0 = 0;
L822e6ec_0822e6e4:
    r2 += 1;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    r3 = r3 - 0x30;
    uint32_t r1 = r3 & 0xff;
    if (r1 > 9)
        return r0;
L822e6fa_0822e6e4:
    r0 = r4 * r0 + r3;
    goto L822e6ec_0822e6e4;
}
