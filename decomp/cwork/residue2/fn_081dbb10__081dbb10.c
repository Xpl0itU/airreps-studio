/*
 * fn_081dbb10 — S865 CM4 image, flash 0x081dbb10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   rsb.w r0, r0, #0x10
 *   lsls r1, r0
 *   sxth r1, r1
 *   asr.w r0, r1, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbb10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x10 - a0;
    uint32_t r1 = a1 << (r0 & 0xff); /* lsls r1, r0 */

    r1 = (uint32_t)(int32_t)(int16_t)(uint16_t)r1; /* sxth r1, r1 */
    r0 = (uint32_t)((int32_t)r1 >> (r0 & 0xff)); /* asr.w r0, r1, r0 */
    return r0;
}
