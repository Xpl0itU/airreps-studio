/*
 * fn_081efedc — S705 CM4 image, flash 0x081EFEDC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L81efee8_081efedc
 *   strb r0, [r3, #6]
 *   movs r0, #0
 *   bx lr
 * .L81efee8_081efedc:
 *   movs r0, #1
 *   bx lr
 *   .word 0x142311d8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081efedc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142311d8;
    if (r3 == 0) {
        return 1;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint8_t)a0;
    return 0;
}
