/*
 * fn_0825e616 — S705 CM4 image, flash 0x0825E616, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #4
 *   b.w ext_0825e57c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825e57c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825e616(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    return ext_0825e57c(4, r1, r2, a3);
}
