/*
 * fn_081e5098 — S705 CM4 image, flash 0x081e5098, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   b.w ext_081cfa84
 *   .word 0xdeadcafe  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cfa84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081cfa84(0xdeadcafeu, a1, a2, a3);
}
