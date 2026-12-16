/*
 * fn_0823edec — S705 CM4 image, flash 0x0823edec, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   b.w ext_081ed2e2
 *   .word 0x0609fb0d  @ pool +0x14
 *   .word 0x08330cb4  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed2e2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823edec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0609fb0du;
    uint32_t r0 = 0x08330cb4u;
    uint32_t r2 = 0;
    uint32_t r3 = a3;
    r0 = ext_08302348(r0, r1, r2, r3);
    return ext_081ed2e2(r0, r1, r2, r3);
}
