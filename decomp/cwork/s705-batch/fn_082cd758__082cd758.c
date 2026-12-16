/*
 * fn_082cd758 — S705 CM4 image, flash 0x082cd758, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   bl ext_08295098
 *   ldr r0, [pc, #0x10]
 *   bl ext_08295098
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08295098
 *   .word 0x14244674  @ pool +0x18
 *   .word 0x14244668  @ pool +0x1c
 *   .word 0x1424465c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08295098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cd758(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = 0x14244674;
    r0 = ext_08295098(r0, a1, a2, a3);
    r0 = 0x14244668;
    r0 = ext_08295098(r0, a1, a2, a3);
    r0 = 0x1424465c;
    return ext_08295098(r0, a1, a2, a3);
}
