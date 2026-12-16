/*
 * fn_0825cb54 — S705 CM4 image, flash 0x0825cb54, 16 bytes.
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
 *   bl ext_08302348
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x060bc55c  @ pool +0x10
 *   .word 0x08330db0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825cb54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08302348(0x08330db0, 0x060bc55c, 0, a3);
    return 0;
}
