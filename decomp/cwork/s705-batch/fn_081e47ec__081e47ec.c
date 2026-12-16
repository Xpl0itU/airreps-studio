/*
 * fn_081e47ec — S705 CM4 image, flash 0x081e47ec, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bhi .L81e47f6_081e47ec
 *   uxtb r0, r0
 *   b.w ext_081cb794
 *   .L81e47f6_081e47ec:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb794(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e47ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 2u) {
        return a0;
    }
    return ext_081cb794(a0 & 0xffu, a1, a2, a3);
}
