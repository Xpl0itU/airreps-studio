/*
 * fn_081da7dc — S865 CM4 image, flash 0x081da7dc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [r0, #4]
 *   ldr r3, [r0, #8]
 *   add r1, r4
 *   lsls r2, r3, #1
 *   cmp.w r1, r3, lsl #1
 *   it hs
 *   subhs r1, r1, r2
 *   str r1, [r0, #4]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081da7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1 = a1 + r4;
    uint32_t r2 = r3 << 1;

    if (r1 >= (r3 << 1)) { /* cmp.w r1, r3, lsl #1 */
        r1 = r1 - r2;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r1;
    return a0;
}
