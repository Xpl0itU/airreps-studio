/*
 * fn_081e4570 — S705 CM4 image, flash 0x081e4570, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0x4c
 *   mla.w r0, r0, r2, r3
 *   b.w ext_081e3080
 *   .word 0x0428f270  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e3080(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x0428f270;
    uint32_t r2 = 0x4c;
    uint32_t r0 = a0 * r2 + r3;
    return ext_081e3080(r0, a1, r2, r3);
}
