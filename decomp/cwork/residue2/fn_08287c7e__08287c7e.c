/*
 * fn_08287c7e — S865 CM4 image, flash 0x08287c7e, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8287c88_08287c7e
 *   movs r3, #0
 *   strh r3, [r0, #0xc]
 *   strh r3, [r0, #0x10]
 *   strb r3, [r0, #0x1c]
 * .L8287c88_08287c7e:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08287c7e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 == 0) {
        goto L8287c88_08287c7e;
    }
    r3 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1c) = (uint8_t)r3;

L8287c88_08287c7e:
    return a0;
}
