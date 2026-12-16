/*
 * fn_0823ea8c — S705 CM4 image, flash 0x0823ea8c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   ldrb r1, [r4]
 *   bl ext_081e4794
 *   ldrb r3, [r4]
 *   cbnz r3, .L823eaa6_0823ea8c
 *   movs r0, #0x19
 *   bl ext_083024e8
 *   movs r3, #1
 *   strb r3, [r4]
 * .L823eaa6_0823ea8c:
 *   pop {r4, pc}
 *   .word 0x1423a375  @ pool +0x1c
 *   .word 0x0609f866  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4794(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083024e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823ea8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a375u;
    uint32_t r0 = 0x0609f866u;
    uint32_t r1 = *(uint8_t *)(uintptr_t)r4;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r0 = ext_081e4794(r0, r1, r2, r3);
    r3 = *(uint8_t *)(uintptr_t)r4;
    if (r3 == 0) {
        r0 = 0x19;
        r0 = ext_083024e8(r0, r1, r2, r3);
        r3 = 1;
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    }
    return r0;
}
