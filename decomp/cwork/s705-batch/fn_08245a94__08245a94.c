/*
 * fn_08245a94 — S705 CM4 image, flash 0x08245a94, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r3, #2
 *   movs r2, #1
 *   bl ext_08302348
 *   movs r0, #2
 *   pop {r3, pc}
 *   .word 0x060a35dc  @ pool +0x14
 *   .word 0x08330db0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08245a94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060a35dcu;
    uint32_t r0 = 0x08330db0u;
    uint32_t r3 = 2;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return 2;
}
