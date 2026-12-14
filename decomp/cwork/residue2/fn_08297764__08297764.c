/*
 * fn_08297764 — S865 CM4 image, flash 0x08297764, 40 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x18]
 *   ldrb r3, [r1]
 *   cbz r3, .L829777e_08297764
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cbz r2, .L829777e_08297764
 *   movs r2, #0
 *   strb r2, [r1]
 *   ldr r0, [pc, #0x10]
 *   strb r2, [r3]
 *   mov r1, r2
 *   b.w ext_081fd558
 * .L829777e_08297764:
 *   bx lr
 *   .word 0x14241a09  @ pool +0x1c
 *   .word 0x14241a08  @ pool +0x20
 *   .word 0x24000016  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08297764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x14241a09u; /* ldr r1, [pc, #0x18] — literal pool value */
    uint32_t r3 = *(uint8_t *)(uintptr_t)r1;
    uint32_t p2;
    uint32_t r0;
    uint32_t r2;

    if (r3 == 0) {
        goto L829777e_08297764;
    }
    p2 = 0x14241a08u; /* ldr r3, [pc, #0x18] — literal pool value */
    if (*(uint8_t *)(uintptr_t)p2 == 0) {
        goto L829777e_08297764;
    }
    r2 = 0;
    *(uint8_t *)(uintptr_t)r1 = (uint8_t)r2;
    r0 = 0x24000016u; /* ldr r0, [pc, #0x10] — literal pool value */
    *(uint8_t *)(uintptr_t)p2 = (uint8_t)r2;
    return ext_081fd558(r0, 0, a2, a3);

L829777e_08297764:
    return a0;
}
