/*
 * fn_0824837c — S705 CM4 image, flash 0x0824837c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08249e48
 *   bl ext_08249fb8
 *   ldr r1, [pc, #0x14]
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   b.w ext_082276cc
 *   .word 0x060a61d1  @ pool +0x20
 *   .word 0x08330db0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082276cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824837c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08249e48(a0, a1, a2, a3);
    uint32_t r1;
    uint32_t r3;
    uint32_t r2;

    r0 = ext_08249fb8(r0, a1, a2, a3);
    r1 = 0x060a61d1;
    r3 = r0;
    r2 = 1;
    r0 = 0x08330db0;
    (void)ext_08302348(r0, r1, r2, r3);
    return ext_082276cc(r0, r1, r2, a3);
}
