/*
 * fn_081e4f72 — S705 CM4 image, flash 0x081e4f72, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0
 *   bl ext_08300f68
 *   subs r0, #4
 *   it ne
 *   movne.w r0, #-1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08300f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4f72(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08300f68(0, a1, a2, a3);
    r0 = r0 - 4u;
    if (r0 != 0) {
        r0 = 0xffffffffu;
    }
    return r0;
}
