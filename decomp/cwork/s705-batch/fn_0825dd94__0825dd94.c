/*
 * fn_0825dd94 — S705 CM4 image, flash 0x0825DD94, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   push {r3, lr}
 *   mov r1, r0
 *   mov r0, r3
 *   bl ext_0826404c
 *   .L825dda0_0825dd94:
 *   b .L825dda0_0825dd94
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825dd94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    uint32_t r0 = a3;
    (void)ext_0826404c(r0, r1, r2, a3);
L825dda0_0825dd94:
    goto L825dda0_0825dd94;
}
