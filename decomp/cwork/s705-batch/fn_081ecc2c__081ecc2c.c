/*
 * fn_081ecc2c — S705 CM4 image, flash 0x081ecc2c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081f6fe8
 *   cbz r4, .L81ecc42_081ecc2c
 *   ldr r0, [r4, #4]
 *   cbz r0, .L81ecc42_081ecc2c
 *   pop.w {r4, lr}
 *   b.w ext_081ed104
 * .L81ecc42_081ecc2c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6fe8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ecc2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081f6fe8(a0, a1, a2, a3);
    if (r4 == 0) {
        return r0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    if (r0 == 0) {
        return r0;
    }
    return ext_081ed104(r0, a1, a2, a3);
}
