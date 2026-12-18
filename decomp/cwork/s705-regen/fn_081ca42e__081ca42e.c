/*
 * fn_081ca42e — S705 CM4 image, flash 0x081ca42e, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   mov.w r4, #0x400
 *   add.w r4, r4, #0x32
 *   mov.w r5, #0
 *   mov.w r1, #0
 *   b ext_081ca2e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ca2e4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ca42e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x400u;
    uint32_t r5;
    r4 = r4 + 0x32u;
    r5 = 0;
    (void)r4;
    (void)r5;
    return ext_081ca2e4(a0, 0u, a2, a3);
}
