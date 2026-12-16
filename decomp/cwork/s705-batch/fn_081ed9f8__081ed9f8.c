/*
 * fn_081ed9f8 — S705 CM4 image, flash 0x081ed9f8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r3, .L81eda08_081ed9f8
 *   bl ext_081e1df6
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 * .L81eda06_081ed9f8:
 *   pop {r3, pc}
 * .L81eda08_081ed9f8:
 *   movs r0, #2
 *   b .L81eda06_081ed9f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e1df6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed9f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 != 0) {
        return 2;
    }
    uint32_t r0 = ext_081e1df6(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
