/*
 * fn_081e98d4 — S705 CM4 image, flash 0x081e98d4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #8]
 *   movs r3, #0
 *   str r3, [r0]
 *   strh r3, [r0, #4]
 *   str r3, [r0, #8]
 *   bx lr
 *   .word 0x14230848  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e98d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x14230848;
    *(uint32_t *)(uintptr_t)r0 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = 0;
    return r0;
}
