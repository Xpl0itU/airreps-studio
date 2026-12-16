/*
 * fn_081fd220 — S705 CM4 image, flash 0x081fd220, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   strd.w r2, r1, [sp]
 *   bl ext_081fbfa0
 *   ldrd.w r2, r1, [sp]
 *   mov r3, r0
 *   mov r0, r4
 *   add sp, #8
 *   pop.w {r4, lr}
 *   b.w ext_081fc02c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fbfa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc02c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd220(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fbfa0(a0, a1, a2, a3);
    return ext_081fc02c(a0, a1, a2, r0);
}
