/*
 * fn_081f5cbc — S705 CM4 image, flash 0x081f5cbc, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81f5cc2_081f5cbc
 *   b.w ext_081ed104
 *   .L81f5cc2_081f5cbc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed104(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5cbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_081ed104(a0, a1, a2, a3);
}
