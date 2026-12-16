/*
 * fn_08353fe8 — S705 CM4 image, flash 0x08353fe8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08353fb4
 *   pop.w {r3, lr}
 *   movs r1, #0x14
 *   movs r0, #0x6d
 *   b.w ext_08352f1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08352f1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08353fb4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08353fe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08353fb4(a0, a1, a2, a3);
    a1 = 0x14;
    a0 = 0x6d;
    return ext_08352f1c(a0, a1, a2, a3);
}
