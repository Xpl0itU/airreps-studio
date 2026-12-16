/*
 * fn_081fca6c — S705 CM4 image, flash 0x081fca6c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3]
 *   cbz r0, .L81fca7e_081fca6c
 *   bl ext_083015a8
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 * .L81fca7e_081fca6c:
 *   pop {r3, pc}
 *   .word 0x14231d54  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083015a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fca6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14231d54;
    if (r0 != 0) {
        r0 = ext_083015a8(r0, a1, a2, a3);
        if (r0 != 0) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
    return r0;
}
