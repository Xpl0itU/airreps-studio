/*
 * fn_0822e6a4 — S705 CM4 image, flash 0x0822e6a4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #9
 *   bl ext_0823c744
 *   cbnz r0, .L822e6b6_0822e6a4
 * .L822e6ae_0822e6a4:
 *   pop.w {r3, lr}
 *   b.w ext_081d0f3e
 * .L822e6b6_0822e6a4:
 *   movs r0, #1
 *   b .L822e6ae_0822e6a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c744(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822e6a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 9;
    r0 = ext_0823c744(r0, a1, a2, a3);
    if (r0 != 0)
        goto L822e6b6_0822e6a4;
L822e6ae_0822e6a4:
    return ext_081d0f3e(r0, a1, a2, a3);
L822e6b6_0822e6a4:
    r0 = 1;
    goto L822e6ae_0822e6a4;
}
