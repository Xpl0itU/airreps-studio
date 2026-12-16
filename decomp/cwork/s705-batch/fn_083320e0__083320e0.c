/*
 * fn_083320e0 — S705 CM4 image, flash 0x083320e0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   bl ext_08332092
 *   uxtb r3, r3
 *   bic.w r0, r0, #0xff
 *   orrs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08332092(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083320e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = r0;
    r0 = r1;
    r0 = ext_08332092(r0, r1, r2, r3);
    r3 = r3 & 0xffu;
    r0 = (r0 & ~0xffu) | r3;
    return r0;
}
