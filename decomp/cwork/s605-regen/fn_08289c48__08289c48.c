/*
 * fn_08289c48 — S605 CM4 image, flash 0x08289C48, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *     add r1, sp, #0x20
 *     mov r0, r4
 *     bl ext_08289860
 *     b ext_08289af8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08289860(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08289af8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289c48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t stack[0x24];
    uint32_t r0, r1;
    uint32_t r4 = 0;

    r1 = (uint32_t)(uintptr_t)(stack + 0x20);
    r0 = r4;
    (void)ext_08289860(r0, r1, a2, a3);
    return ext_08289af8(r0, r1, a2, a3);
}
