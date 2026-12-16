/*
 * fn_082c710c — S705 CM4 image, flash 0x082c710c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #5]
 *   cbnz r3, .L82c7114_082c710c
 *   b.w ext_082c7030
 *   .L82c7114_082c710c:
 *   b.w ext_082c70a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c7030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c70a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c710c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
    if (r3 != 0) {
        goto L82c7114_082c710c;
    }
    return ext_082c7030(a0, a1, a2, r3);
L82c7114_082c710c:
    return ext_082c70a0(a0, a1, a2, r3);
}
