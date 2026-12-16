/*
 * fn_081f6c90 — S705 CM4 image, flash 0x081f6c90, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x1c]
 *   ldr r4, [r5]
 *   cbnz r4, .L81f6caa_081f6c90
 *   movs r0, #0xa4
 *   bl ext_081ed0e8
 *   str r0, [r5]
 *   cbz r0, .L81f6cac_081f6c90
 *   movs r2, #0xa4
 *   mov r1, r4
 *   bl ext_08262838
 *   .L81f6caa_081f6c90:
 *   movs r0, #1
 *   .L81f6cac_081f6c90:
 *   pop {r3, r4, r5, pc}
 *   .word 0x142316c8  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6c90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x142316c8;
    if (r4 != 0) {
        return 1;
    }
    uint32_t r0 = ext_081ed0e8(0xa4, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0x142316c8 = r0;
    if (r0 == 0) {
        return 0;
    }
    (void)ext_08262838(r0, 0, 0xa4, a3);
    return 1;
}
