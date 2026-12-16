/*
 * fn_082444f4 — S705 CM4 image, flash 0x082444f4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_082444c4
 *   cmp r0, #0
 *   ite eq
 *   moveq r4, #2
 *   movne r4, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060a2098  @ pool +0x20
 *   .word 0x08330db0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082444c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082444f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082444c4(a0, a1, a2, a3);
    uint32_t r4 = (r0 == 0) ? 2 : 0;
    uint32_t r1 = 0x060a2098u;
    r0 = 0x08330db0u;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return r4;
}
