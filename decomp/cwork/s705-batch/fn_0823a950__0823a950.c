/*
 * fn_0823a950 — S705 CM4 image, flash 0x0823a950, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   movs r0, #0
 *   b.w ext_0823a91a
 *   .word 0x0833106c  @ pool +0x18
 *   .word 0x0609ce9b  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823a91a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823a950(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0833106cu;
    uint32_t r1 = 0x0609ce9bu;
    uint32_t r2 = 0u;
    uint32_t r3 = a3;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = 0u;
    return ext_0823a91a(r0, r1, r2, r3);
}
