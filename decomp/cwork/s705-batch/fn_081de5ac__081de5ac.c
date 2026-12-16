/*
 * fn_081de5ac — S705 CM4 image, flash 0x081DE5AC, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #0x63
 *   bl ext_081de540
 *   vcvt.u32.f32 s15, s0
 *   vmov.w r0, s15
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de540(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de5ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081de540(a0, 0x63, a2, a3);
    union { uint32_t u; float f; } s0 = { r0 };
    uint32_t s15 = (uint32_t)s0.f;
    r0 = s15;
    return r0;
}
