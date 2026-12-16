/*
 * fn_0826facc — S705 CM4 image, flash 0x0826facc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   movs r1, #0
 *   bl ext_0827dbfc
 *   cbz r0, .L826fade_0826facc
 *   str r4, [r0, #8]
 *   movs r0, #0
 * .L826fadc_0826facc:
 *   pop {r4, pc}
 * .L826fade_0826facc:
 *   ldr r0, [pc, #4]
 *   b .L826fadc_0826facc
 *   .word 0x03fffff1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827dbfc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826facc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_0827dbfc(a0, 0, a2, a3);
    if (r0 == 0) {
        return 0x03fffff1u;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r4;
    return 0;
}
