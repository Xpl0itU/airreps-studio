/*
 * fn_081cee80 — S705 CM4 image, flash 0x081cee80, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr r1, [r3]
 *   b.w ext_081cee50
 *   .word 0x14209860  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cee50(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cee80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14209860u;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r3;
    return ext_081cee50(a0, r1, a2, r3);
}
