/*
 * fn_08246190 — S705 CM4 image, flash 0x08246190, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldrh r4, [r3]
 *   ldr r0, [pc, #0x18]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   subs r3, r4, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r4, pc}
 *   .word 0x1423a940  @ pool +0x1c
 *   .word 0x060a3db4  @ pool +0x20
 *   .word 0x08330db0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08246190(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423a940u;
    uint32_t r1 = 0x060a3db4u;
    uint32_t r4 = *(uint16_t *)(uintptr_t)r3;
    uint32_t r0 = 0x08330db0u;
    r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    r3 = r4 - 1;
    uint32_t carry = (r3 == 0) ? 1u : 0u;
    r0 = 0u - r3;
    return r0 + r3 + carry;
}
