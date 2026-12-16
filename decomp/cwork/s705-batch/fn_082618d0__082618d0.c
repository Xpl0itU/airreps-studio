/*
 * fn_082618d0 — S705 CM4 image, flash 0x082618d0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   bl ext_081fd85c
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_081fd85c
 *   .word 0x08321870  @ pool +0x14
 *   .word 0x08321954  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd85c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082618d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08321870;

    (void)ext_081fd85c(r0, a1, a2, a3);
    r0 = 0x08321954;
    return ext_081fd85c(r0, a1, a2, a3);
}
