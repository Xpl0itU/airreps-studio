/*
 * fn_0825d9a8 — S705 CM4 image, flash 0x0825d9a8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08258720
 *   subs r0, #0x10
 *   uxtb r0, r0
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08258720(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d9a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08258720(a0, a1, a2, a3);
    r0 = (r0 - 0x10) & 0xff;
    if (r0 > 1) {
        return 0;
    }
    return 1;
}
