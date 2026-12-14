/*
 * fn_08287cb0 — S865 CM4 image, flash 0x08287cb0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L8287cbe_08287cb0
 *   cbz r0, .L8287cbe_08287cb0
 *   ldrh r0, [r0, #4]
 *   b.w ext_08287c8c
 * .L8287cbe_08287cb0:
 *   bx lr
 *   .word 0x142418c9  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08287c8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08287cb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    /* ldr r3, [pc, #0xc] then ldr r3, [r3] — literal pool value as a pointer */
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142418c9u;
    uint32_t r0 = a0;

    if (r3 == 0) {
        goto L8287cbe_08287cb0;
    }
    if (r0 == 0) {
        goto L8287cbe_08287cb0;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    return ext_08287c8c(r0, a1, a2, r3);

L8287cbe_08287cb0:
    return r0;
}
