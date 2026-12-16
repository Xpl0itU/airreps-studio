/*
 * fn_08282570 — S705 CM4 image, flash 0x08282570, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #0
 *   bl ext_081fc2f0
 *   ldr r0, [pc, #8]
 *   pop {r3, pc}
 *   .word 0x0603a1e7  @ pool +0x10
 *   .word 0x08307943  @ pool +0x14
 *   .word 0x03fffff5  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08282570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0603a1e7;
    uint32_t r0 = 0x08307943;
    uint32_t r2 = 0;
    (void)ext_081fc2f0(r0, r1, r2, a3);
    r0 = 0x03fffff5;
    return r0;
}
