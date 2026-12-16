/*
 * fn_081ece3a — S705 CM4 image, flash 0x081ece3a, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xff
 *   push {r3, lr}
 *   beq .L81ece48_081ece3a
 *   bl ext_081ec544
 *   movs r0, #0
 * .L81ece46_081ece3a:
 *   pop {r3, pc}
 * .L81ece48_081ece3a:
 *   mov.w r0, #-1
 *   b .L81ece46_081ece3a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec544(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ece3a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 == 0xff) {
        goto L81ece48_081ece3a;
    }
    r0 = ext_081ec544(r0, a1, a2, a3);
    r0 = 0;
L81ece46_081ece3a:
    return r0;
L81ece48_081ece3a:
    r0 = 0xffffffffu;
    goto L81ece46_081ece3a;
}
