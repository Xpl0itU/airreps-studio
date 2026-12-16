/*
 * fn_0824e7ec — S705 CM4 image, flash 0x0824e7ec, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   sub sp, #0xb8
 *   mov r4, r0
 *   mov r0, sp
 *   bl ext_0823c980
 *   ldrh.w r0, [sp, #0xa]
 *   cmp r0, r4
 *   ite ge
 *   movge r0, #2
 *   movlt r0, #1
 *   add sp, #0xb8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823c980(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824e7ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t sp[0xb8];
    uint32_t r4 = a0;
    (void)ext_0823c980((uint32_t)(uintptr_t)sp, a1, a2, a3);
    uint32_t r0 = *(uint16_t *)(sp + 0xa);
    if ((int32_t)r0 >= (int32_t)r4) {
        return 2;
    } else {
        return 1;
    }
}
