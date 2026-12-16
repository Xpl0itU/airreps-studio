/*
 * fn_08262990 — S705 CM4 image, flash 0x08262990, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r0
 *   mov r0, r1
 *   ldr r1, [pc, #0xc]
 *   lsls r3, r2, #3
 *   strh r3, [r1, #0x30]
 *   bl ext_082628f8
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x0424a240  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082628f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08262990(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r2 = r0;
    r0 = r1;
    r1 = 0x0424a240;
    r3 = r2 << 3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 0x30) = (uint16_t)r3;
    (void)ext_082628f8(r0, r1, r2, r3);
    return 0;
}
