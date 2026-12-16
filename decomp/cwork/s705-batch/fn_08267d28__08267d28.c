/*
 * fn_08267d28 — S705 CM4 image, flash 0x08267d28, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   bl ext_081fc2f0
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3]
 *   pop {r3, pc}
 *   .word 0x06042f66  @ pool +0x14
 *   .word 0x08307935  @ pool +0x18
 *   .word 0x14240f1c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08267d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x06042f66u;
    uint32_t r0 = 0x08307935u;
    r0 = ext_081fc2f0(r0, r1, r2, a3);
    uint32_t r3 = 0x14240f1cu;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    return r0;
}
