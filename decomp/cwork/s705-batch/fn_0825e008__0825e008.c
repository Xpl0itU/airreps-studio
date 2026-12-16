/*
 * fn_0825e008 — S705 CM4 image, flash 0x0825E008, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   .L825e00a_0825e008:
 *   bl ext_0822bbbc
 *   b .L825e00a_0825e008
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822bbbc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825e008(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
L825e00a_0825e008:
    r0 = ext_0822bbbc(r0, r1, r2, r3);
    goto L825e00a_0825e008;
}
