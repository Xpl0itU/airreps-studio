/*
 * fn_0828d18c — S705 CM4 image, flash 0x0828d18c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r6
 *   mov r0, r4
 *   bl ext_0828c2e8
 *   b ext_0828cd6c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828c2e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828cd6c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d18c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r4;
    uint32_t r6;
    (void)a0;
    (void)a1;
    r1 = r6;
    r0 = r4;
    r0 = ext_0828c2e8(r0, r1, a2, a3);
    return ext_0828cd6c(r0, r1, a2, a3);
}
