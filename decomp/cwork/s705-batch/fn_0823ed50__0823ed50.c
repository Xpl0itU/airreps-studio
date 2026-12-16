/*
 * fn_0823ed50 — S705 CM4 image, flash 0x0823ed50, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081d0f84
 *   cmp r0, r4
 *   ite hs
 *   movhs r0, #0
 *   movlo r0, #1
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823ed50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081d0f84(a0, a1, a2, a3);
    return (r0 >= r4) ? 0 : 1;
}
