/*
 * fn_081dba2c — S705 CM4 image, flash 0x081dba2c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2]
 *   cbz r1, .L81dba3e_081dba2c
 *   orrs r0, r3
 * .L81dba36_081dba2c:
 *   str r0, [r2]
 *   movs r0, #1
 *   b.w ext_08301258
 * .L81dba3e_081dba2c:
 *   bic.w r0, r3, r0
 *   b .L81dba36_081dba2c
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301258(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dba2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)(uintptr_t)r2;
    uint32_t r0;
    if (a1 == 0) {
        r0 = r3 & ~a0;
    } else {
        r0 = a0 | r3;
    }
    *(uint32_t *)(uintptr_t)r2 = r0;
    return ext_08301258(1, a1, a2, a3);
}
