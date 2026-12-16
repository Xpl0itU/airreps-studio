/*
 * fn_081e3a18 — S705 CM4 image, flash 0x081e3a18, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r1, #0
 *   movs r2, #6
 *   str r1, [r0]
 *   strh r1, [r0, #4]
 *   add r0, r2
 *   b.w ext_0820c1dc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e3a18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)a0 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = 0;
    return ext_0820c1dc(a0 + 6, 0, 6, a3);
}
