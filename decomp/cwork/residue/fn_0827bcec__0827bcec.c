/*
 * fn_0827bcec — S865 CM4 image, flash 0x0827bcec, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   add.w r1, r0, #9
 *   movs r0, #0
 *   bl ext_08281af0
 *   adds r0, #9
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827bcec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1 = a0 + 9;

    r0 = 0;
    r0 = ext_08281af0(r0, r1, a2, a3);
    r0 = r0 + 9;
    return r0;
}
