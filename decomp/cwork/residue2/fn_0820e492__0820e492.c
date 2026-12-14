/*
 * fn_0820e492 — S865 CM4 image, flash 0x0820e492, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   str r0, [sp, #4]
 *   bl ext_08309830
 *   ldr r2, [sp, #4]
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_0820e48e
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e492(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t saved = a0; /* str r0, [sp, #4] — sp-relative local slot */
    uint32_t r0 = ext_08309830(a0, a1, a2, a3);
    uint32_t r4 = r0;
    uint32_t r2 = saved;

    (void)ext_0820e48e(r0, 0, r2, a3);
    return r4;
}
