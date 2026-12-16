/*
 * fn_0834e2dc — S705 CM4 image, flash 0x0834e2dc, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldr r0, [r0, #8]
 *   cbz r0, .L834e2ec_0834e2dc
 *   bl ext_0833f284
 *   movs r3, #0
 *   str r3, [r4, #8]
 *   .L834e2ec_0834e2dc:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f284(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834e2dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    if (r0 != 0) {
        r0 = ext_0833f284(r0, a1, a2, a3);
        uint32_t r3 = 0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r3;
    }
    return r0;
}
