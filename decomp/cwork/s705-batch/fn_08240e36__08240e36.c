/*
 * fn_08240e36 — S705 CM4 image, flash 0x08240e36, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825b148
 *   cmp r0, #1
 *   beq .L8240e4a_08240e36
 *   cmp r0, #2
 *   ite ne
 *   movne r0, #0x23
 *   moveq r0, #0x11
 * .L8240e48_08240e36:
 *   pop {r3, pc}
 * .L8240e4a_08240e36:
 *   movs r0, #0x19
 *   b .L8240e48_08240e36
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240e36(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0825b148(a0, a1, a2, a3);
    if (r0 == 1) {
        r0 = 0x19;
    } else if (r0 != 2) {
        r0 = 0x23;
    } else {
        r0 = 0x11;
    }
    return r0;
}
