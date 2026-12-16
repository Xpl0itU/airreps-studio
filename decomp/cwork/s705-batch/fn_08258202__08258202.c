/*
 * fn_08258202 — S705 CM4 image, flash 0x08258202, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #0
 *   push {r4, lr}
 *   mov r0, r1
 *   bl ext_0822a30c
 *   mov r4, r0
 *   bl ext_082581f0
 *   orr.w r0, r0, r4, lsl #4
 *   uxtb r0, r0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822a30c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082581f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258202(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r1 = 0;
    r0 = r1;
    r0 = ext_0822a30c(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082581f0(r0, r1, r2, r3);
    r0 = r0 | (r4 << 4);
    r0 = r0 & 0xff;
    return r0;
}
