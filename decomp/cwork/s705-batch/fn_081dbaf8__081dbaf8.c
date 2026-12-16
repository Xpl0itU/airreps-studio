/*
 * fn_081dbaf8 — S705 CM4 image, flash 0x081dbaf8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081dbae0
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   ldr.w r0, [r3, #0x84]
 *   sbfx.w r0, r0, #0x10, #7
 *   pop {r3, pc}
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dbae0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dbaf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081dbae0(a0, a1, a2, a3);
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x84);
    return (uint32_t)((int32_t)(r0 << 9) >> 25);
}
