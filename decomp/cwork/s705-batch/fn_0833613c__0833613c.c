/*
 * fn_0833613c — S705 CM4 image, flash 0x0833613c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L8336150_0833613c
 *   ldr r1, [pc, #0x10]
 *   movw.w r2, #0x712
 *   add.w r0, r1, #0x3a
 *   bl ext_08337f68
 *   .L8336150_0833613c:
 *   ldr r0, [r4, #0x38]
 *   pop {r4, pc}
 *   .word 0x0601639e  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08337f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833613c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 == 0) {
        uint32_t r1 = 0x0601639e;
        uint32_t r2 = 0x712;
        uint32_t r0 = r1 + 0x3a;
        (void)ext_08337f68(r0, r1, r2, a3);
    }
    return *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x38);
}
