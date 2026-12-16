/*
 * fn_08252838 — S705 CM4 image, flash 0x08252838, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r4, lr}
 * mov r3, r0
 * mov r4, r0
 * ldr r1, [pc, #0x10]
 * ldr r0, [pc, #0x10]
 * movs r2, #1
 * bl ext_08302348
 * ldr r3, [pc, #0xc]
 * strb r4, [r3]
 * pop {r4, pc}
 * .word 0x060b0fe7  @ pool +0x18
 * .word 0x08330d40  @ pool +0x1c
 * .word 0x1423ab90  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08252838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = a0;
    uint32_t r1 = 0x060b0fe7;
    uint32_t r0 = 0x08330d40;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    r3 = 0x1423ab90;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    return a0;
}
