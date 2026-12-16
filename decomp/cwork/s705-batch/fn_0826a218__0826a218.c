/*
 * fn_0826a218 — S705 CM4 image, flash 0x0826a218, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb r3, [r4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_081fc2c4
 *   ldrb r0, [r4]
 *   pop {r4, pc}
 *   .word 0x14240f30  @ pool +0x14
 *   .word 0x060411d2  @ pool +0x18
 *   .word 0x08307935  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826a218(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14240f30;
    uint32_t r1 = 0x060411d2;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r4;
    uint32_t r0 = 0x08307935;
    uint32_t r2 = 1;

    (void)ext_081fc2c4(r0, r1, r2, r3);
    r0 = *(uint8_t *)(uintptr_t)r4;
    return r0;
}
