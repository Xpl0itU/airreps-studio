/*
 * fn_08261568 — S705 CM4 image, flash 0x08261568, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0826146c
 *   ldr r0, [pc, #4]
 *   pop {r3, pc}
 *   .word 0x14208898  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826146c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0826146c(a0, a1, a2, a3);
    return 0x14208898u;
}
