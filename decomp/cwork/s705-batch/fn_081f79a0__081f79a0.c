/*
 * fn_081f79a0 — S705 CM4 image, flash 0x081f79a0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   ldm r5!, {r0, r1, r2, r3}
 *   sub sp, #0x1c
 *   add r4, sp, #4
 *   stm r4!, {r0, r1, r2, r3}
 *   ldr r3, [r5]
 *   str r3, [r4]
 *   add r1, sp, #4
 *   movs r0, #8
 *   bl ext_081fa44c
 *   add sp, #0x1c
 *   pop {r4, r5, pc}
 *   .word 0x083028d0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa44c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f79a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t buf[5];
    for (uint32_t i = 0; i < 5; i++) {
        buf[i] = *(uint32_t *)(uintptr_t)(0x083028d0u + i * 4u);
    }
    return ext_081fa44c(8, (uint32_t)(uintptr_t)buf, buf[2], buf[4]);
}
