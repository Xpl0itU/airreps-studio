/*
 * fn_081f4f80 — S705 CM4 image, flash 0x081f4f80, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   cbz r0, .L81f4f92_081f4f80
 *   cbz r1, .L81f4f92_081f4f80
 *   movs r1, #4
 *   bl ext_082f9b1c
 *   movs r3, #0
 *   strb r3, [r4]
 *   .L81f4f92_081f4f80:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f9b1c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f4f80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = a0;
    if (a0 != 0 && r4 != 0) {
        r0 = ext_082f9b1c(a0, 4, a2, a3);
        *(uint8_t *)((uint8_t *)(uintptr_t)r4) = 0;
    }
    return r0;
}
