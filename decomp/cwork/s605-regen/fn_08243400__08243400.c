/*
 * fn_08243400 — S605 CM4 image, flash 0x08243400, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r0, r1, r4, lr}
 * ldr r4, [pc, #0x18]
 * ldr r3, [r4]
 * cbnz r3, .L8243418_08243400
 * ldr r2, [pc, #0x14]
 * str r2, [sp]
 * ldr r0, [pc, #0x14]
 * mov r2, r3
 * movs r1, #0xa
 * bl ext_08305188
 * str r0, [r4]
 * .L8243418_08243400:
 * add sp, #8
 * pop {r4, pc}
 * .word 0x1423a828
 * .word 0x08243561
 * .word 0x08312977
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305188(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08243400(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4 = 0;
    r4 = 0x08243561;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4);
    if (r3 != 0) {
        goto L8243418_08243400;
    }
    r2 = 0x08243561;
    r0 = 0x08243561;
    r2 = r3;
    r1 = 0xa;
    r0 = ext_08305188(r0, r1, r2, r3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4) = r0;
L8243418_08243400:
    return r0;
}
