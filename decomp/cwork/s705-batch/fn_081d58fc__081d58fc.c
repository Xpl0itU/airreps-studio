/*
 * fn_081d58fc — S705 CM4 image, flash 0x081d58fc, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movw.w r0, #0x2904
 *   b.w ext_081d1ad8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1ad8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d58fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d1ad8(0x2904, a1, a2, a3);
}
