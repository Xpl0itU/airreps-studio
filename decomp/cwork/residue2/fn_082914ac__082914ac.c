/*
 * fn_082914ac — S865 CM4 image, flash 0x082914ac, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r1, .L82914b4_082914ac
 *   movs r1, #0x17
 * .L82914b0_082914ac:
 *   b.w ext_0827a440
 * .L82914b4_082914ac:
 *   movs r1, #0x1b
 *   b .L82914b0_082914ac
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827a440(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082914ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;

    if (r1 != 0) {
        goto L82914b4_082914ac;
    }
    r1 = 0x17;
    goto L82914b0_082914ac;

L82914b4_082914ac:
    r1 = 0x1b;

L82914b0_082914ac:
    return ext_0827a440(a0, r1, a2, a3);
}
