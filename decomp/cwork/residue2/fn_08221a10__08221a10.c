/*
 * fn_08221a10 — S865 CM4 image, flash 0x08221a10, 32 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #2
 *   bl ext_0821e638
 *   ldr r1, [sp, #4]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #6
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_08309de0
 *   .word 0x14234848  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221a10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t saved = a0; /* str r0, [sp, #4] — sp-relative local slot */
    uint32_t r1 = a0;
    uint32_t r0;
    uint32_t r2;

    (void)ext_0821e638(2, r1, a2, a3);
    r1 = saved; /* ldr r1, [sp, #4] */
    r0 = 0x14234848u; /* ldr r0, [pc, #0xc] — literal pool value */
    r2 = 6;
    return ext_08309de0(r0, r1, r2, a3);
}
