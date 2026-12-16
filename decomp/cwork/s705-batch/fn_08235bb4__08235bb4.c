/*
 * fn_08235bb4 — S705 CM4 image, flash 0x08235bb4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [sp, #0x10]
 *   str r4, [sp]
 *   bl ext_08226bf4
 *   movs r0, #0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226bf4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08235bb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack[5] = {a0, a1, 0, 0, 0};
    uint32_t r4 = stack[4];
    stack[0] = r4;
    (void)ext_08226bf4(a0, a1, a2, a3);
    return 0;
}
