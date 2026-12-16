/*
 * fn_082c82d4 — S705 CM4 image, flash 0x082c82d4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1]
 *   push {r4, lr}
 *   mov r4, r1
 *   cbnz r3, .L82c82e2_082c82d4
 *   bl ext_082c82b0
 *   str r0, [r4]
 *   .L82c82e2_082c82d4:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c82b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c82d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a1;
    uint32_t r4 = a1;
    uint32_t r0 = a0;
    if (r3 == 0) {
        r0 = ext_082c82b0(r0, a1, a2, r3);
        *(uint32_t *)(uintptr_t)r4 = r0;
    }
    return r0;
}
