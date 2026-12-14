/*
 * fn_081e30bc — S865 CM4 image, flash 0x081e30bc, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [sp, #8]
 *   subs r0, r3, r0
 *   cmp r0, r4
 *   beq .L81e30d0_081e30bc
 *   cmp r1, r2
 *   ite ls
 *   subls r0, r3, r2
 *   subhi r0, r1, r2
 * .L81e30ce_081e30bc:
 *   pop {r4, pc}
 * .L81e30d0_081e30bc:
 *   movs r0, #0
 *   b .L81e30ce_081e30bc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e30bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* ldr r4, [sp, #8] — incoming stack argument, not in the signature */
    uint32_t r0 = a3 - a0;

    if (r0 == r4) {
        goto L81e30d0_081e30bc;
    }
    if (a1 <= a2) {
        r0 = a3 - a2;
    } else {
        r0 = a1 - a2;
    }
    goto L81e30ce_081e30bc;

L81e30d0_081e30bc:
    r0 = 0;

L81e30ce_081e30bc:
    return r0;
}
