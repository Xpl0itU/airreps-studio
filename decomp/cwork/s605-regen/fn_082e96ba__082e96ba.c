/*
 * fn_082e96ba — S605 CM4 image, flash 0x082E96BA, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [sp, #4]
 *   ldr r3, [r3]
 *   str.w r3, [r4, #0x87c]
 *   b ext_082e95d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e95d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e96ba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3;
    uint8_t stack[8];
    uint8_t *sp = stack;
    r3 = *(uint32_t *)((uint8_t *)sp + 4);
    r3 = *(uint32_t *)r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x87c) = r3;
    return ext_082e95d4(a0, a1, a2, r3);
}
