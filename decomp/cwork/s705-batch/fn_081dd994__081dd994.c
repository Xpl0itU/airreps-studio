/*
 * fn_081dd994 — S705 CM4 image, flash 0x081dd994, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81dd9a0_081dd994
 *   bl ext_081de3fc
 *   movs r0, #0
 * .L81dd99e_081dd994:
 *   pop {r3, pc}
 * .L81dd9a0_081dd994:
 *   mov.w r0, #-1
 *   b .L81dd99e_081dd994
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de3fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dd994(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0xffffffffu;
    }
    (void)ext_081de3fc(a0, a1, a2, a3);
    return 0;
}
