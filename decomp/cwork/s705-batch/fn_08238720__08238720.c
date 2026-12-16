/*
 * fn_08238720 — S705 CM4 image, flash 0x08238720, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r3, #1
 *   movs r2, #0
 *   movw.w r0, #0x2c03
 *   bl ext_081d9428
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   bl ext_08302348
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x0609b6d5  @ pool +0x20
 *   .word 0x08330fa8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08238720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = r0;
    r3 = 1u;
    r2 = 0u;
    r0 = 0x2c03u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r1 = 0x0609b6d5u;
    r0 = 0x08330fa8u;
    r2 = 0u;
    r0 = ext_08302348(r0, r1, r2, r3);
    return 0u;
}
