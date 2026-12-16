/*
 * fn_081e3094 — S705 CM4 image, flash 0x081e3094, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r1, .L81e309e_081e3094
 *   ldr r3, [r0]
 *   ldr r0, [r0, #0xc]
 * .L81e309a_081e3094:
 *   subs r0, r3, r0
 *   bx lr
 * .L81e309e_081e3094:
 *   ldr r3, [r0, #0x1c]
 *   ldr r0, [r0, #0x28]
 *   b .L81e309a_081e3094
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e3094(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r0;
    if (a1 == 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);
    } else {
        r3 = *(uint32_t *)(uintptr_t)a0;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    }
L81e309a_081e3094:
    return r3 - r0;
}
