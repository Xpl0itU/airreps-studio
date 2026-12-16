/*
 * fn_081e5f9c — S705 CM4 image, flash 0x081e5f9c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0
 *   add r2, sp, #4
 *   str r3, [sp, #4]
 *   bl ext_08301ea8
 *   ldr r0, [sp, #4]
 *   lsrs r0, r0, #5
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   movs r0, r0
 *   push {r4, r5, lr}
 *   sub sp, #0x1c
 *   mov r4, r1
 *   str r0, [sp, #0x14]
 *   mov r5, r2
 *   bl ext_081cf478
 *   ldr r3, [sp, #0x14]
 *   cbz r0, .L81e5fea_081e5f9c
 *   strd.w r5, r0, [sp, #4]
 *   ldr r1, [pc, #0x24]
 *   ldr r0, [pc, #0x24]
 *   str r4, [sp]
 *   movs r2, #4
 *   bl ext_08301288
 *   ldr r1, [pc, #0x20]
 *   movw.w r2, #0x1b5
 *   add.w r0, r1, #0x36
 *   add sp, #0x1c
 *   pop.w {r4, r5, lr}
 *   b.w ext_08264098
 *   .L81e5fea_081e5f9c:
 *   add sp, #0x1c
 *   pop {r4, r5, pc}
 *   .word 0x0601b0d2  @ pool +0x54
 *   .word 0x08331114  @ pool +0x58
 *   .word 0x0601b133  @ pool +0x5c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf478(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ea8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5f9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot4 = 0;
    (void)ext_08301ea8(a0, a1, (uint32_t)(uintptr_t)&slot4, 0);
    return slot4 >> 5;

    {
        uint32_t r4 = a1;
        uint32_t slot14 = a0;
        uint32_t r5 = a2;
        uint32_t r0 = ext_081cf478(a0, a1, a2, a3);
        uint32_t r3 = slot14;
        if (r0 == 0) {
            goto L81e5fea_081e5f9c;
        }
        uint32_t slot4b = r5;
        uint32_t slot8 = r0;
        (void)slot4b;
        (void)slot8;
        uint32_t r1 = 0x0601b0d2;
        r0 = 0x08331114;
        (void)ext_08301288(r0, r1, 4, r3);
        r1 = 0x0601b133;
        r0 = r1 + 0x36;
        return ext_08264098(r0, r1, 0x1b5, r3);
    L81e5fea_081e5f9c:
        return r0;
    }
}
