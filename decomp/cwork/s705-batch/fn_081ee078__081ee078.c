/*
 * fn_081ee078 — S705 CM4 image, flash 0x081ee078, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cbz r0, .L81ee092_081ee078
 *   ldr r4, [r0, #4]
 *   cbz r4, .L81ee092_081ee078
 *   ldrb r1, [r4, #4]
 *   ldr r0, [r4]
 *   bl ext_081ecd38
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081ed104
 * .L81ee092_081ee078:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecd38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed104(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ee078(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r0 == 0) {
        return r0;
    }
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r4 == 0) {
        return r0;
    }
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r0 = *(uint32_t *)(uintptr_t)r4;
    r0 = ext_081ecd38(r0, r1, r2, r3);
    return ext_081ed104(r4, r1, r2, r3);
}
