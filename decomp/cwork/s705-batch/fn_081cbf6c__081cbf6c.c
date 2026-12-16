/*
 * fn_081cbf6c — S705 CM4 image, flash 0x081cbf6c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #1
 *   movs r0, #0
 *   bl ext_081cbf28
 *   movs r1, #1
 *   mov r0, r1
 *   bl ext_081cbf28
 *   pop.w {r3, lr}
 *   movs r1, #1
 *   movs r0, #2
 *   b.w ext_081cbf28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cbf28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cbf6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r1 = 1;
    r0 = 0;
    (void)ext_081cbf28(r0, r1, r2, r3);
    r1 = 1;
    r0 = r1;
    (void)ext_081cbf28(r0, r1, r2, r3);
    r1 = 1;
    r0 = 2;
    return ext_081cbf28(r0, r1, r2, r3);
}
