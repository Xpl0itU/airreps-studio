/*
 * fn_082e2680 — S705 CM4 image, flash 0x082e2680, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08301fc8
 *   ldr r3, [pc, #0x18]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bl ext_08301748
 *   movs r2, #0
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   mov r0, r2
 *   b.w ext_081fd324
 *   .word 0x14209095  @ pool +0x20
 *   .word 0x060d1f8c  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301748(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e2680(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08301fc8(a0, a1, a2, a3);
    uint32_t r3 = 0x14209095;
    uint32_t r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    (void)ext_08301748(a0, a1, r2, a3);
    r2 = 0;
    uint32_t r1 = 0x060d1f8c;
    uint32_t r0 = r2;
    return ext_081fd324(r0, r1, r2, a3);
}
