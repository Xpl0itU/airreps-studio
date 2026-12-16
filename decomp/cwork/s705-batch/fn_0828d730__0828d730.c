/*
 * fn_0828d730 — S705 CM4 image, flash 0x0828d730, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r2, .L828d738_0828d730
 *   movs r2, #0x17
 * .L828d734_0828d730:
 *   b.w ext_082769fc
 * .L828d738_0828d730:
 *   movs r2, #0x1b
 *   b .L828d734_0828d730
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082769fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d730(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2;
    if (r2 != 0) {
        goto L828d738_0828d730;
    }
    r2 = 0x17;
L828d734_0828d730:
    return ext_082769fc(a0, a1, r2, a3);
L828d738_0828d730:
    r2 = 0x1b;
    goto L828d734_0828d730;
}
