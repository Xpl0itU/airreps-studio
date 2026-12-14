/*
 * fn_081cd3d0 — S865 CM4 image, flash 0x081cd3d0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   sub sp, #8
 *   ldr r3, [r0, #0xc]
 *   str r3, [sp, #4]
 *   ldr r3, [r0, #0xc]
 *   bic.w r3, r3, #1
 *   str r3, [r0, #0xc]
 *   ldr r0, [sp, #4]
 *   add sp, #8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cd3d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t slot = r3; /* str r3, [sp, #4] — sp-relative local slot */

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 = r3 & ~1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    return slot; /* ldr r0, [sp, #4] */
}
