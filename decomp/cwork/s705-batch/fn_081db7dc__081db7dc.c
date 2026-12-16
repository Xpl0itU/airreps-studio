/*
 * fn_081db7dc — S705 CM4 image, flash 0x081DB7DC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cbz r2, .L81db7e8_081db7dc
 *   ldrd.w r2, r0, [r3, #0x38]
 *   bx r2
 * .L81db7e8_081db7dc:
 *   bx lr
 *   .word 0x1420aa44  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1420aa44;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0) {
        return a0;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x38);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x3c);
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r2)(r0, a1, r2, r3);
}
