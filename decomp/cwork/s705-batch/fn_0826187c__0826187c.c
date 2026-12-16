/*
 * fn_0826187c — S705 CM4 image, flash 0x0826187c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   mov r0, r2
 *   cbnz r1, .L8261892_0826187c
 *   cbz r3, .L826188e_0826187c
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0x44
 *   bl ext_08301508
 *   .L826188e_0826187c:
 *   movs r0, #0x44
 *   b .L8261894_0826187c
 *   .L8261892_0826187c:
 *   movs r0, #0
 *   .L8261894_0826187c:
 *   pop {r3, pc}
 *   .word 0x142088bc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826187c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r1 = r0;
    r0 = r2;
    if (r1 != 0)
        goto L8261892_0826187c;
    if (r3 == 0)
        goto L826188e_0826187c;
    r1 = 0x142088bc;
    r2 = 0x44;
    (void)ext_08301508(r0, r1, r2, r3);
L826188e_0826187c:
    r0 = 0x44;
    goto L8261894_0826187c;
L8261892_0826187c:
    r0 = 0;
L8261894_0826187c:
    return r0;
}
