/*
 * fn_081e4960 — S705 CM4 image, flash 0x081e4960, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   movs r2, #1
 *   str r2, [r3]
 *   bl ext_08262e2c
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_08302348
 *   .word 0x142306bc  @ pool +0x1c
 *   .word 0x06019c77  @ pool +0x20
 *   .word 0x08331248  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262e2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4960(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142306bcu;
    uint32_t r2 = 1;
    *(uint32_t *)(uintptr_t)r3 = r2;
    (void)ext_08262e2c(a0, a1, r2, r3);
    uint32_t r1 = 0x06019c77u;
    uint32_t r0 = 0x08331248u;
    r2 = 0;
    return ext_08302348(r0, r1, r2, a3);
}
