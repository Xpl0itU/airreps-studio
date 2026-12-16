/*
 * fn_0820c954 — S705 CM4 image, flash 0x0820c954, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   mov r1, r2
 *   b.w ext_0820c838
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3 = a3;
    r2 = 0;
    r1 = r2;
    return ext_0820c838(r0, r1, r2, r3);
}
