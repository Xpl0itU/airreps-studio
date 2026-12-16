/*
 * fn_0825bde4 — S705 CM4 image, flash 0x0825bde4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r2
 *   mov r4, r0
 *   cbz r0, .L825bdf8_0825bde4
 *   ldr r0, [r0, #4]
 *   cbz r0, .L825bdf8_0825bde4
 *   cbz r1, .L825bdf4_0825bde4
 *   cbnz r2, .L825bdfa_0825bde4
 *   .L825bdf4_0825bde4:
 *   movs r3, #0
 *   strh r3, [r4]
 *   .L825bdf8_0825bde4:
 *   pop {r3, r4, r5, pc}
 *   .L825bdfa_0825bde4:
 *   bl ext_08301508
 *   strh r5, [r4]
 *   b .L825bdf8_0825bde4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825bde4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a2;
    uint32_t r4 = a0;
    if (a0 == 0) {
        return 0;
    }
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r0 == 0) {
        return 0;
    }
    if (a1 == 0 || a2 == 0) {
        *(uint16_t *)(uintptr_t)r4 = 0;
        return r0;
    }
    r0 = ext_08301508(r0, a1, a2, a3);
    *(uint16_t *)(uintptr_t)r4 = (uint16_t)r5;
    return r0;
}
