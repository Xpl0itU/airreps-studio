/*
 * fn_0824449c — S705 CM4 image, flash 0x0824449c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0820e45c
 *   mov r3, r0
 *   cbz r4, .L82444b2_0824449c
 *   cmp r0, #3
 *   ite ls
 *   movls r3, #0
 *   movhi r3, #1
 *   strb r3, [r4]
 *   .L82444b2_0824449c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e45c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824449c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0820e45c(a0, a1, a2, a3);
    uint32_t r3 = r0;
    if (r4 != 0) {
        if (r0 <= 3)
            r3 = 0;
        else
            r3 = 1;
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    }
    return r0;
}
