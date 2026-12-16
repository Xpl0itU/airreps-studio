/*
 * fn_0820c16c — S705 CM4 image, flash 0x0820c16c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   str r0, [sp, #4]
 *   bl ext_08301578
 *   mov r4, r0
 *   cbz r0, .L820c180_0820c16c
 *   ldr r2, [sp, #4]
 *   movs r1, #0
 *   bl ext_0820c160
 * .L820c180_0820c16c:
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c160(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c16c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = ext_08301578(a0, a1, a2, a3);
    if (r4 != 0) {
        (void)ext_0820c160(r4, 0, a0, a3);
    }
    return r4;
}
