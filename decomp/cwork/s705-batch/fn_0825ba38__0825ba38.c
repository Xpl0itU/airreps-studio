/*
 * fn_0825ba38 — S705 CM4 image, flash 0x0825ba38, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   cbz r4, .L825ba46_0825ba38
 *   ldrb.w r0, [r4, #0x2d]
 *   .L825ba44_0825ba38:
 *   pop {r4, pc}
 *   .L825ba46_0825ba38:
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   mov r2, r4
 *   bl ext_08302348
 *   mov r0, r4
 *   b .L825ba44_0825ba38
 *   .word 0x1423aed8  @ pool +0x1c
 *   .word 0x08330db0  @ pool +0x20
 *   .word 0x060ba78f  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825ba38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aed8;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    if (r4 != 0) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x2d);
    }
    (void)ext_08302348(0x08330db0, 0x060ba78f, r4, r3);
    return r4;
}
