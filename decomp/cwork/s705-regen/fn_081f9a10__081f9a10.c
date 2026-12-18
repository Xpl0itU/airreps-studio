/*
 * fn_081f9a10 — S705 CM4 image, flash 0x081F9A10, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0825b332
 *   strb.w r0, [sp, #0xf]
 *   movs r2, #1
 *   add.w r1, sp, #0xf
 *   b ext_081f9a08
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f9a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b332(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f9a10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp;
    ext_0825b332(a0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)sp + 0xf) = (uint8_t)a0;
    a2 = 1;
    a1 = sp + 0xf;
    return ext_081f9a08(a0, a1, a2, a3);
}
