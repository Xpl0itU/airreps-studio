/*
 * fn_081d854c — S605 CM4 image, flash 0x081D854C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov.w r3, #0x100
 *   str r3, [r4]
 *   b ext_081d83f2
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_081d83f2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d854c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    a3 = 0x100;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x0) = a3;
    return ext_081d83f2(a0, a1, a2, a3);
}
