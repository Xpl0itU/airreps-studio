/*
 * fn_081eda0c — S705 CM4 image, flash 0x081eda0c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r3, .L81eda1c_081eda0c
 *   bl ext_081e1dee
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 * .L81eda1a_081eda0c:
 *   pop {r3, pc}
 * .L81eda1c_081eda0c:
 *   movs r0, #2
 *   b .L81eda1a_081eda0c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e1dee(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eda0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 != 0) {
        return 2;
    }
    uint32_t r0 = ext_081e1dee(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
