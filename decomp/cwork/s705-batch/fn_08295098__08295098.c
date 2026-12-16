/*
 * fn_08295098 — S705 CM4 image, flash 0x08295098, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #0xc
 *   mov r4, r0
 *   movs r1, #0
 *   bl ext_08262838
 *   strd.w r4, r4, [r4]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_08262838(a0, 0, 0xc, a3);
    *(uint32_t *)(uintptr_t)r4 = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r4;
    return r0;
}
