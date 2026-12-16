/*
 * fn_081cc984 — S705 CM4 image, flash 0x081cc984, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   sub.w r2, r0, #8
 *   uxtb r3, r2
 *   cmp r3, #3
 *   mov.w r3, #1
 *   itete ls
 *   lslls r3, r2
 *   ldrhi r2, [pc, #0xc]
 *   ldrls r2, [pc, #0x10]
 *   subhi r0, #0xc
 *   it hi
 *   lslhi r3, r0
 *   str r3, [r2]
 *   bx lr
 *   .word 0xc900000c  @ pool +0x20
 *   .word 0xa00a000c  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r2 = a0 - 8u;
    uint32_t r3 = r2 & 0xffu;
    uint32_t r0 = a0;
    if (r3 <= 3u) {
        uint32_t sh = r2 & 0xffu;
        r3 = 1u << sh;
        r2 = 0xa00a000cu;
        (void)r3;
    } else {
        r2 = 0xc900000cu;
        r0 = a0 - 0xcu;
        uint32_t sh = r0 & 0xffu;
        r3 = (sh >= 32u) ? 0u : (1u << sh);
    }
    *(uint32_t *)(uintptr_t)r2 = r3;
    return r0;
}
