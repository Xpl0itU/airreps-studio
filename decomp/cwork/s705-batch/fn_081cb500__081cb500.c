/*
 * fn_081cb500 — S705 CM4 image, flash 0x081cb500, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r0, [r1, #1]
 *   ldrb r1, [r1]
 *   cbz r1, .L81cb50c_081cb500
 *   movs r1, #0
 *   b.w ext_081cb310
 *   .L81cb50c_081cb500:
 *   b.w ext_081cb3e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cb3e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cb500(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t r1 = *(uint8_t *)(uintptr_t)a1;
    if (r1 == 0)
        return ext_081cb3e8(r0, 0, a2, a3);
    return ext_081cb310(r0, 0, a2, a3);
}
