/*
 * fn_081f7830 — S605 CM4 image, flash 0x081F7830, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldr r3, [pc, #8]
 * mov r1, r0
 * ldr r0, [r3]
 * adds r0, #0xa0
 * b.w ext_081ecfce
 * .word 0x1423164c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecfce(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7830(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x081f783c;
    uint32_t r1 = a0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    r0 = r0 + 0xa0u;
    return ext_081ecfce(r0, r1, a2, r3);
}
