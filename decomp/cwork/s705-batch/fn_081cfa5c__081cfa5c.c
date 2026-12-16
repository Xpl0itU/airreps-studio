/*
 * fn_081cfa5c — S705 CM4 image, flash 0x081cfa5c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0
 *   bl ext_081cfebc
 *   ldr r3, [pc, #4]
 *   movs r0, #0
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x14209b0c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cfebc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cfa5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081cfebc(0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0x14209b0cu = 0;
    return 0;
}
