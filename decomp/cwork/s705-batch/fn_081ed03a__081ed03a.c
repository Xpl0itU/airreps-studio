/*
 * fn_081ed03a — S705 CM4 image, flash 0x081ed03a, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08225eb0
 *   adds r3, r0, #1
 *   beq .L81ed04c_081ed03a
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 * .L81ed04a_081ed03a:
 *   pop {r3, pc}
 * .L81ed04c_081ed03a:
 *   movs r0, #0xff
 *   b .L81ed04a_081ed03a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225eb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed03a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08225eb0(a0, a1, a2, a3);
    if (r0 + 1 == 0) {
        goto L81ed04c_081ed03a;
    }
    if (r0 != 0) {
        r0 = 1;
    }
L81ed04a_081ed03a:
    return r0;
L81ed04c_081ed03a:
    r0 = 0xff;
    goto L81ed04a_081ed03a;
}
