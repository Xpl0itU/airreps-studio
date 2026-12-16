/*
 * fn_0825f9dc — S705 CM4 image, flash 0x0825F9DC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   push {r4, lr}
 *   movs r4, #0
 *   strb r4, [r3]
 *   bl ext_0825f8d0
 *   ldr r3, [pc, #0x14]
 *   ldrb r3, [r3]
 *   cbnz r3, .L825f9f6_0825f9dc
 *   pop.w {r4, lr}
 *   b.w ext_0825ed54
 *   .L825f9f6_0825f9dc:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423ffca  @ pool +0x20
 *   .word 0x14240010  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825ed54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f8d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825f9dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ffcau;
    uint32_t r4 = 0;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    uint32_t r0 = ext_0825f8d0(a0, a1, a2, a3);
    r3 = *(uint8_t *)(uintptr_t)0x14240010;
    if (r3 != 0) {
        goto L825f9f6_0825f9dc;
    }
    return ext_0825ed54(r0, a1, a2, a3);
L825f9f6_0825f9dc:
    return r4;
}
