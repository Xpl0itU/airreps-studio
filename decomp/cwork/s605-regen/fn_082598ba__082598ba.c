/*
 * fn_082598ba — S605 CM4 image, flash 0x082598BA, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r6
 *   mov r1, sb
 *   mov r0, r4
 *   bl ext_0825d58c
 *   b ext_08259434
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_08259434(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_0825d58c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082598ba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    uint32_t r2;
    uint32_t r1;
    uint32_t r0;
    uint32_t sb = 0;
    r2 = r6;
    r1 = sb;
    r0 = r4;
    (void)ext_0825d58c(r0, r1, r2, a3);
    return ext_08259434(r0, r1, r2, a3);
}
