/*
 * fn_0823fcb2 — S865 CM4 image, flash 0x0823fcb2, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 * .L823fcb4_0823fcb2:
 *   cbnz r3, .L823fcb8_0823fcb2
 *   bx lr
 * .L823fcb8_0823fcb2:
 *   ldr r3, [r3, #0x20]
 *   b .L823fcb4_0823fcb2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823fcb2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);

L823fcb4_0823fcb2:
    if (r3 != 0) {
        goto L823fcb8_0823fcb2;
    }
    return a0;

L823fcb8_0823fcb2:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
    goto L823fcb4_0823fcb2;
}
