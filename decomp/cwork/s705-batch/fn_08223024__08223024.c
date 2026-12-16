/*
 * fn_08223024 — S705 CM4 image, flash 0x08223024, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   ldrsb.w r3, [r3]
 *   cmp r3, r0
 *   bne .L8223038_08223024
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   ldr r3, [r0, #0x44]
 *   bx r3
 *   .L8223038_08223024:
 *   movs r0, #0
 *   bx lr
 *   .word 0x142355b0  @ pool +0x18
 *   .word 0x142353cc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08223024(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = *(uint32_t *)(uintptr_t)0x142355b0u;
    int32_t c = (int32_t)*(int8_t *)(uintptr_t)p;
    if ((uint32_t)c == a0) {
        uint32_t r0 = *(uint32_t *)(uintptr_t)0x142353ccu;
        uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x44);
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, a1, a2, a3);
    }
    return 0;
}
