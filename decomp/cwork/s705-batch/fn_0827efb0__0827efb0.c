/*
 * fn_0827efb0 — S705 CM4 image, flash 0x0827efb0, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r0
 *   ldr r0, [pc, #8]
 *   bl ext_0827e16a
 *   cbz r0, .L827efbe_0827efb0
 *   ldr r0, [r0]
 *   .L827efbe_0827efb0:
 *   pop {r3, pc}
 *   .word 0x142413d6  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e16a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827efb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = 0x142413d6u;
    (void)a2;
    r0 = ext_0827e16a(r0, a1, r2, a3);
    if (r0 != 0) {
        r0 = *(uint32_t *)(uintptr_t)r0;
    }
    return r0;
}
