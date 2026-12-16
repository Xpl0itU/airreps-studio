/*
 * fn_0821ba34 — S705 CM4 image, flash 0x0821ba34, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0821b770
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_0821b8f0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821b770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821b8f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821ba34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_0821b770(a0, a1, a2, a3);
    return ext_0821b8f0(r4, a1, a2, a3);
}
