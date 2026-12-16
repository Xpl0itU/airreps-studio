/*
 * fn_081cf478 — S705 CM4 image, flash 0x081cf478, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r2
 *   mov r2, r1
 *   bic.w r1, r0, #0x8000000
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302718
 *   cbz r0, .L81cf492_081cf478
 *   pop.w {r3, lr}
 *   b.w ext_081cf230
 *   .L81cf492_081cf478:
 *   pop {r3, pc}
 *   .word 0x14209864  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf478(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t saved_r3 = a3;
    uint32_t r3 = a2;
    uint32_t r2 = a1;
    uint32_t r1 = a0 & ~0x08000000u;
    uint32_t r0 = 0x14209864u;
    r0 = ext_08302718(r0, r1, r2, r3);
    if (r0 == 0) {
        return r0;
    }
    r3 = saved_r3;
    return ext_081cf230(r0, r1, r2, r3);
}
