/*
 * fn_081fc390 — S705 CM4 image, flash 0x081fc390, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   cbz r3, .L81fc398_081fc390
 *   bx r3
 * .L81fc398_081fc390:
 *   bx lr
 *   .word 0x14231d48  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fc390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14231d48u;
    if (r3 != 0) {
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, a1, a2, r3);
    }
    return a0;
}
