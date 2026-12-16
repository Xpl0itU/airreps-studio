/*
 * fn_081cc1ca — S705 CM4 image, flash 0x081cc1ca, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * .L81cc1ca_081cc1ca:
 *   ldr r3, [r0, #0x28]
 *   lsls r3, r3, #0x1a
 *   bpl .L81cc1ca_081cc1ca
 *   str r1, [r0, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc1ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3;
    (void)a2;
    (void)a3;
L81cc1ca_081cc1ca:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x28);
    r3 = r3 << 0x1a;
    if ((int32_t)r3 >= 0) {
        goto L81cc1ca_081cc1ca;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r1;
    return r0;
}
