/*
 * fn_082832fc — S865 CM4 image, flash 0x082832fc, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fc740
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc740(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082832fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fc740(a0, a1, a2, a3);
    return 0;
}
