/*
 * fn_08252694 — S705 CM4 image, flash 0x08252694, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r3, lr}
 * movs r1, #0
 * movs r0, #1
 * bl ext_082525d0
 * pop.w {r3, lr}
 * ldr r1, [pc, #8]
 * ldr r0, [pc, #8]
 * movs r2, #0
 * b.w ext_08302348
 * .word 0x060b0d4a  @ pool +0x18
 * .word 0x08330db0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082525d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08252694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_082525d0(1, 0, a2, a3);
    uint32_t r1 = 0x060b0d4a;
    uint32_t r0 = 0x08330db0;
    uint32_t r2 = 0;
    return ext_08302348(r0, r1, r2, a3);
}
