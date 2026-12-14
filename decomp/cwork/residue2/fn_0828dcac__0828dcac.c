/*
 * fn_0828dcac — S865 CM4 image, flash 0x0828dcac, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082832d0
 *   uxth r1, r4
 *   movs r0, #0x19
 *   bl ext_0827b7fc
 *   pop.w {r4, lr}
 *   b.w ext_082832ec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827b7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828dcac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0;

    (void)ext_082832d0(a0, a1, a2, a3);
    r0 = ext_0827b7fc(0x19, r4 & 0xffffu, a2, a3); /* uxth r1, r4; movs r0, #0x19 */
    return ext_082832ec(r0, r4 & 0xffffu, a2, a3);
}
