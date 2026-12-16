/*
 * fn_081f4788 — S705 CM4 image, flash 0x081f4788, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   cbz r3, .L81f4790_081f4788
 *   strh r0, [r3, #0xa]
 *   .L81f4790_081f4788:
 *   bx lr
 *   .word 0x14231640  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f4788(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14231640;
    if (r3 != 0) {
        *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0xa) = (uint16_t)a0;
    }
    return a0;
}
