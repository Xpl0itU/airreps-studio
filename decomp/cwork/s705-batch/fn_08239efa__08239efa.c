/*
 * fn_08239efa — S705 CM4 image, flash 0x08239efa, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L8239f06_08239efa
 *   bl ext_0823a8f6
 *   strb r0, [r4]
 * .L8239f06_08239efa:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823a8f6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08239efa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a0;
    if (r0 != 0u) {
        r0 = ext_0823a8f6(r0, a1, a2, a3);
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r0;
    }
    return r0;
}
