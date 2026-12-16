/*
 * fn_083378d4 — S705 CM4 image, flash 0x083378d4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L83378e2_083378d4
 *   pop.w {r4, lr}
 *   b.w ext_08336e36
 *   .L83378e2_083378d4:
 *   mov r2, r0
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   bl ext_08337b78
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060a0780  @ pool +0x1c
 *   .word 0x08331264  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08336e36(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08337b78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083378d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 == 0) {
        uint32_t r2 = a0;
        uint32_t r1 = 0x060a0780;
        uint32_t r0 = 0x08331264;
        (void)ext_08337b78(r0, r1, r2, a3);
        return r4;
    }
    return ext_08336e36(a0, a1, a2, a3);
}
