/*
 * fn_081e646c — S705 CM4 image, flash 0x081e646c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r3, r0
 *   mov r4, r1
 *   ldr r2, [pc, #0x18]
 *   movs r1, #5
 *   mov r0, sp
 *   bl ext_082fe668
 *   mov r2, r4
 *   mov r1, sp
 *   ldr r0, [pc, #0xc]
 *   bl ext_081e7b58
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x08306b91  @ pool +0x20
 *   .word 0x08306b94  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e7b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fe668(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e646c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = a1;
    uint32_t r2 = 0x08306b91;
    uint32_t sp_buf[2] = { a0, a1 };
    uint32_t r1 = 5;
    (void)ext_082fe668((uint32_t)(uintptr_t)sp_buf, r1, r2, r3);
    r2 = r4;
    uint32_t r0 = 0x08306b94;
    return ext_081e7b58(r0, (uint32_t)(uintptr_t)sp_buf, r2, r3);
}
