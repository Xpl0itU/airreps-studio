/*
 * fn_082722f4 — S705 CM4 image, flash 0x082722f4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r0, r2
 *   mov r4, r2
 *   bl ext_08271a54
 *   cbz r0, .L8272306_082722f4
 *   movs r1, #3
 *   bl ext_08271834
 * .L8272306_082722f4:
 *   ldrh r0, [r4, #0x16]
 *   movs r1, #0x13
 *   bl ext_08271ff8
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271834(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271a54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271ff8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082722f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a2;
    uint32_t r0 = ext_08271a54(a2, a1, a2, a3);
    if (r0 != 0) {
        r0 = ext_08271834(r0, 3, a2, a3);
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x16);
    (void)ext_08271ff8(r0, 0x13, a2, a3);
    return 0;
}
