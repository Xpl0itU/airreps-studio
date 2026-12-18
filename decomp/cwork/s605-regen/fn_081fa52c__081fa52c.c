/*
 * fn_081fa52c — S605 CM4 image, flash 0x081FA52C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0825d48e
 *   strb.w r0, [sp, #0xf]
 *   movs r2, #1
 *   add.w r1, sp, #0xf
 *   b ext_081fa524
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa524(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d48e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fa52c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t sp[16];

    a0 = ext_0825d48e(a0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)sp + 0xf) = (uint8_t)a0;
    a2 = 1;
    a1 = (uint32_t)(uintptr_t)((uint8_t *)(uintptr_t)sp + 0xf);
    return ext_081fa524(a0, a1, a2, a3);
}
