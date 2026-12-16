/*
 * fn_081fda26 — S705 CM4 image, flash 0x081fda26, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   str r1, [sp, #4]
 *   bl ext_081fd9ec
 *   ldr r1, [sp, #4]
 *   movs r2, #0xff
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_081ff2bc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd9ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fda26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp4 = a1;
    uint32_t r0 = ext_081fd9ec(a0, a1, a2, a3);
    uint32_t r1 = sp4;
    uint32_t r2 = 0xff;
    return ext_081ff2bc(r0, r1, r2, a3);
}
