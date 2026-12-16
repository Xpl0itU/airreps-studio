/*
 * fn_08336c6c — S705 CM4 image, flash 0x08336c6c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0
 *   bl ext_08337f18
 *   cmp r0, #4
 *   bne .L8336c80_08336c6c
 *   pop.w {r3, lr}
 *   b.w ext_08336b80
 *   .L8336c80_08336c6c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08336b80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08337f18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08336c6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t r0 = 0;
    r0 = ext_08337f18(r0, a1, a2, a3);
    if (r0 == 4) {
        return ext_08336b80(r0, a1, a2, a3);
    }
    return r0;
}
