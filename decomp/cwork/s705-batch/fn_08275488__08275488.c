/*
 * fn_08275488 — S705 CM4 image, flash 0x08275488, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrb r4, [r3, #1]
 *   cbz r4, .L82754a2_08275488
 *   movs r3, #0x2d
 *   movs r2, #1
 *   smlabb.w r4, r3, r4, r2
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   bl ext_081fc2c4
 *   .L82754a2_08275488:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14208a60  @ pool +0x20
 *   .word 0x06046455  @ pool +0x24
 *   .word 0x08307987  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08275488(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14208a60;
    uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    if (r4 != 0) {
        r4 = (uint32_t)((int32_t)0x2d * (int32_t)r4 + 1);
        r3 = r4;
        (void)ext_081fc2c4(0x08307987, 0x06046455, 1, r3);
    }
    return r4;
}
