/*
 * fn_08281a08 — S865 CM4 image, flash 0x08281a08, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   ldr r1, [pc, #0x10]
 *   bl ext_08281ef2
 *   cbz r0, .L8281a1e_08281a08
 *   pop.w {r3, lr}
 *   movs r1, #0
 *   b.w ext_08281eba
 * .L8281a1e_08281a08:
 *   pop {r3, pc}
 *   .word 0x08281ee9  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = 0x08281ee9u; /* ldr r1, [pc, #0x10] — literal pool value */
    uint32_t r0 = ext_08281ef2(a0, r1, r2, a3);

    if (r0 == 0) {
        goto L8281a1e_08281a08;
    }
    /* pop.w {r3, lr} then movs r1, #0 */
    return ext_08281eba(r0, 0, r2, a3);

L8281a1e_08281a08:
    return r0;
}
