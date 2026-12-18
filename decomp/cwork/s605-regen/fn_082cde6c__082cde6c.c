/*
 * fn_082cde6c — S605 CM4 image, flash 0x082CDE6C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   mov r0, r4
 *   bl ext_08305b58
 *   cbnz r0, .L82cde7a_082cde6c
 *   pop {r4, pc}
 *   bl ext_08305558
 *   b .L82cde70_082cde6c
 *   .word 0x14242a1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cde6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x082cde80;
    for (;;) {
        a0 = r4;
        a0 = ext_08305b58(a0, a1, a2, a3);
        if (a0 == 0) {
            break;
        }
        a0 = ext_08305558(a0, a1, a2, a3);
    }
    return a0;
}
