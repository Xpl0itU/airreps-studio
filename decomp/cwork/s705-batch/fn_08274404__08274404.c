/*
 * fn_08274404 — S705 CM4 image, flash 0x08274404, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   bl ext_08274294
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08274294(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274404(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08274294(a2, a1, a2, a3);
    return 0;
}
