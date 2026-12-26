/*
 * fn_0830c414 — S865 CM4 image, flash 0x0830C414, 108 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x0830c414  strb r0, [r0, #0x10]
 *   0x0830c416  str r7, [r5, #0x74]
 *   0x0830c418  ldr r7, [r4, #0x44]
 *   0x0830c41a  lsls r5, r4, #1
 *   0x0830c41c  str r4, [r4, #0x34]
 *   0x0830c41e  ldr r0, [r7, #0x74]
 *   0x0830c420  strb r0, [r4, #0x10]
 *   0x0830c422  str r7, [r5, #0x74]
 *   0x0830c424  ldr r7, [r4, #0x44]
 *   0x0830c426  movs r0, #0x65
 *   0x0830c428  str r0, [r6, #0x54]
 *   0x0830c42a  movs r0, #0x72
 *   0x0830c42c  str r5, [r4, #0x40]
 *   0x0830c42e  strb r5, [r5, #0xd]
 *   0x0830c430  lsrs r5, r1, #8
 *   0x0830c432  str r0, [r0, #0x40]
 *   0x0830c434  ldrb r3, [r4, #1]
 *   0x0830c436  movs r0, #0x6f
 *   0x0830c438  ldr r4, [r6, #0x74]
 *   0x0830c43a  str r7, [r4, #0x74]
 *   0x0830c43c  str r4, [r5, #0x54]
 *   0x0830c43e  strb r7, [r5, #0xc]
 *   0x0830c440  str r4, [r6, #0x54]
 *   0x0830c442  movs r0, #0x70
 *   0x0830c444  strb r3, [r6, #0x11]
 *   0x0830c446  strb r7, [r5, #1]
 *   0x0830c448  lsrs r5, r1, #8
 *   0x0830c44a  strb r0, [r0, #0xc]
 *   0x0830c44c  str r4, [r6, #0x54]
 *   0x0830c44e  lsls r0, r6, #1
 *   0x0830c450  str r4, [r4, #0x34]
 *   0x0830c452  ldr r0, [r7, #0x74]
 *   0x0830c454  strb r0, [r4, #0xc]
 *   0x0830c456  str r4, [r6, #0x14]
 *   0x0830c458  strb r2, [r6, #0x11]
 *   0x0830c45a  strb r0, [r4, #0xc]
 *   0x0830c45c  str r4, [r6, #0x54]
 *   0x0830c45e  movs r0, #0x70
 *   0x0830c460  ldr r4, [r6, #0x74]
 *   0x0830c462  strb r0, [r4, #0x10]
 *   0x0830c464  strb r1, [r4, #9]
 *   0x0830c466  str r7, [r4, #0x54]
 *   0x0830c468  movs r0, #0x74
 *   0x0830c46a  str r3, [r4, #0x14]
 *   0x0830c46c  ldr r0, [r6, #0x14]
 *   0x0830c46e  movs r0, #0x64
 *   0x0830c470  str r5, [r4, #0x40]
 *   0x0830c472  lsrs r5, r1, #8
 *   0x0830c474  str r0, [r0, #0x60]
 *   0x0830c476  ldr r0, [r6, #0x54]
 *   0x0830c478  ldr r4, [r5, #0x74]
 *   0x0830c47a  ldr r3, [r4, #0x34]
 *   0x0830c47c  ldr r4, [pc, #0]
 *   0x0830c47e  str r7, [r5, #0x34]
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0830c414(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v5 = 0;
    uint32_t v7 = 0;
    uint32_t v4 = 0;
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t v6 = 0;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t t7;
    uint32_t t8;
    uint32_t t9;
    uint32_t t10;
    uint32_t t11;
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 16)) = (uint8_t)a0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)v5 + 116)) = (uint32_t)v7;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)v4 + 68));
    *(uint32_t *)(((uint8_t *)(uintptr_t)v4 + 52)) = (uint32_t)v4;
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)t1 + 116));
    *(uint8_t *)(((uint8_t *)(uintptr_t)v4 + 16)) = (uint8_t)t2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)(v4 << 1) + 116)) = (uint32_t)t1;
    t3 = *(uint32_t *)(((uint8_t *)(uintptr_t)v4 + 68));
    *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 84)) = (uint32_t)0x00000065u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)v4 + 64)) = (uint32_t)(v4 << 1);
    *(uint8_t *)(((uint8_t *)(uintptr_t)(v4 << 1) + 13)) = (uint8_t)(v4 << 1);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x00000072u + 64)) = (uint32_t)0x00000072u;
    t4 = *(uint8_t *)(((uint8_t *)(uintptr_t)v4 + 1));
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 116));
    *(uint32_t *)(((uint8_t *)(uintptr_t)t5 + 116)) = (uint32_t)t3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)(a1 >> 8) + 84)) = (uint32_t)t5;
    *(uint8_t *)(((uint8_t *)(uintptr_t)(a1 >> 8) + 12)) = (uint8_t)t3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 84)) = (uint32_t)t5;
    *(uint8_t *)(((uint8_t *)(uintptr_t)v6 + 17)) = (uint8_t)t4;
    *(uint8_t *)(((uint8_t *)(uintptr_t)(a1 >> 8) + 1)) = (uint8_t)t3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x00000070u + 12)) = (uint8_t)0x00000070u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 84)) = (uint32_t)t5;
    *(uint32_t *)(((uint8_t *)(uintptr_t)t5 + 52)) = (uint32_t)t5;
    t6 = *(uint32_t *)(((uint8_t *)(uintptr_t)t3 + 116));
    *(uint8_t *)(((uint8_t *)(uintptr_t)t5 + 12)) = (uint8_t)t6;
    *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 20)) = (uint32_t)t5;
    *(uint8_t *)(((uint8_t *)(uintptr_t)v6 + 17)) = (uint8_t)a2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)t5 + 12)) = (uint8_t)t6;
    *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 84)) = (uint32_t)t5;
    t7 = *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 116));
    *(uint8_t *)(((uint8_t *)(uintptr_t)t7 + 16)) = (uint8_t)0x00000070u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)t7 + 9)) = (uint8_t)a1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)t7 + 84)) = (uint32_t)t3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)t7 + 20)) = (uint32_t)t4;
    t8 = *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 20));
    *(uint32_t *)(((uint8_t *)(uintptr_t)t7 + 64)) = (uint32_t)(a1 >> 8);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x00000064u + 96)) = (uint32_t)0x00000064u;
    t9 = *(uint32_t *)(((uint8_t *)(uintptr_t)v6 + 84));
    t10 = *(uint32_t *)(((uint8_t *)(uintptr_t)(a1 >> 8) + 116));
    t11 = *(uint32_t *)(((uint8_t *)(uintptr_t)t10 + 52));
    *(uint32_t *)(((uint8_t *)(uintptr_t)(a1 >> 8) + 52)) = (uint32_t)t3;
    return t9;
}
