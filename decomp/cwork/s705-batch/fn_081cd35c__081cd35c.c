/*
 * fn_081cd35c — S705 CM4 image, flash 0x081cd35c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   str r4, [sp]
 *   bl ext_081cd560
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd560(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cd35c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0u;
    uint32_t stack0 = r4;
    (void)stack0;
    return ext_081cd560(a0, a1, a2, a3);
}
