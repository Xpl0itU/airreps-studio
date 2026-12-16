/*
 * fn_081ebca4 — S705 CM4 image, flash 0x081ebca4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081e2a70
 *   mov r3, r0
 *   cbz r0, .L81ebcbc_081ebca4
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   movs r0, #0
 * .L81ebcba_081ebca4:
 *   pop {r3, pc}
 * .L81ebcbc_081ebca4:
 *   movs r0, #1
 *   b .L81ebcba_081ebca4
 *   .word 0x08331184  @ pool +0x1c
 *   .word 0x060205c4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2a70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebca4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = ext_081e2a70(a0, a1, a2, a3);
    if (r3 != 0) {
        (void)ext_08302348(0x08331184, 0x060205c4, 1, r3);
        return 0;
    }
    return 1;
}
