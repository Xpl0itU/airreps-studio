/*
 * fn_081f7820 — S605 CM4 image, flash 0x081F7820, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov r1, r0
 *   ldr r0, [r3]
 *   adds r0, #0xa0
 *   b.w ext_081ecfac
 *   .word 0x1423164c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecfac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r3;
    r3 = 0x1423164cu;
    r1 = a0;
    r0 = *(uint32_t *)(uintptr_t)r3;
    r0 += 0xa0u;
    return ext_081ecfac(r0, r1, a2, r3);
}
