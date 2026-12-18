/*
 * fn_081d75a2 — S605 CM4 image, flash 0x081D75A2, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r0
 *   bhi .L81d75ba_081d75a2
 *   ldr r3, [pc, #0x14]
 *   str r0, [r3, #0xc]
 *   movs r3, #0
 *   movs r0, #0x13
 *   mov r1, r3
 *   bl ext_081d942c
 *   movs r0, #0
 * .L81d75b8_081d75a2:
 *   pop {r3, pc}
 * .L81d75ba_081d75a2:
 *   mvn.w r0, #1
 *   b .L81d75b8_081d75a2
 *   .word 0x14209dc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d942c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d75a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3;
    uint32_t r1;
    uint32_t r0;

    (void)a1;
    (void)a3;

    r2 = a0;
    if (0) {
        goto L81d75ba_081d75a2;
    }
    r3 = 0x14209dc0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xc) = a0;
    r3 = 0;
    r0 = 0x13;
    r1 = r3;
    (void)ext_081d942c(r0, r1, r2, r3);
    r0 = 0;
    goto L81d75b8_081d75a2;
L81d75ba_081d75a2:
    r0 = ~1u;
    goto L81d75b8_081d75a2;
L81d75b8_081d75a2:
    return r0;
}
