/*
 * fn_0825b928 — S705 CM4 image, flash 0x0825b928, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #1
 *   strb.w r2, [r3, #0x22]
 *   b.w ext_08219d78
 *   .word 0x1423aedc  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08219d78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b928(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aedc;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x22) = 1;
    return ext_08219d78(a0, a1, 1, r3);
}
