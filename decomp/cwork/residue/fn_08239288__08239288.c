/*
 * fn_08239288 — S865 CM4 image, flash 0x08239288, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8239296_08239288
 *   movs r3, #0
 *   strb.w r3, [r0, #0x34]
 *   str r3, [r0, #0x3c]
 *   mov r0, r3
 *   bx lr
 * .L8239296_08239288:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239288(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 == 0) {
        goto L8239296_08239288;
    }
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x34) = (uint8_t)r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x3c) = r3;
    return r3;
L8239296_08239288:
    return 0xffffffffu;
}
