/*
 * fn_081e50e0 — S705 CM4 image, flash 0x081e50e0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r3, [pc, #0x10]
 *   cmp r2, r3
 *   bne .L81e50f0_081e50e0
 *   ldr r0, [pc, #0x10]
 *   b.w ext_081cfb38
 *   .L81e50f0_081e50e0:
 *   bx lr
 *   .word 0x142306cc  @ pool +0x14
 *   .word 0xdeadcccc  @ pool +0x18
 *   .word 0xcafe0065  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cfb38(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e50e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142306ccu;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = 0xdeadccccu;
    if (r2 != r3) {
        return a0;
    }
    return ext_081cfb38(0xcafe0065u, a1, r2, r3);
}
