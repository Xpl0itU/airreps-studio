/*
 * fn_081db8ec — S705 CM4 image, flash 0x081DB8EC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   lsls r0, r0, #3
 *   ldr r3, [r4, #0x30]
 *   movs r2, #0x7f
 *   lsls r2, r0
 *   bic.w r3, r3, r2
 *   lsl.w r0, r1, r0
 *   orrs r3, r0
 *   str r3, [r4, #0x30]
 *   pop {r4, pc}
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db8ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r0 = a0 << 3;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x30);
    uint32_t r2 = 0x7f << r0;
    r3 = r3 & ~r2;
    r0 = a1 << r0;
    r3 = r3 | r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x30) = r3;
    return r0;
}
