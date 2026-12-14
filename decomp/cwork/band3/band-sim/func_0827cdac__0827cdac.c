/*
 * func_0827cdac — S865 CM4 image, flash 0x0827CDAC, 146 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827cdac  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x0827cdb0  mov r8, r0
 *   0x0827cdb2  mov r0, r1
 *   0x0827cdb4  cbnz r1, #0x827cdc8
 *   0x0827cdb6  ldr r2, [pc, #0x88]
 *   0x0827cdb8  str r0, [sp, #4]
 *   0x0827cdba  movw r3, #0x147
 *   0x0827cdbe  add.w r1, r2, #0x4e
 *   0x0827cdc2  bl #0x81fc7fc
 *   0x0827cdc6  ldr r0, [sp, #4]
 *   0x0827cdc8  bl #0x82752bc
 *   0x0827cdcc  mov r6, r0
 *   0x0827cdce  ldr r0, [pc, #0x74]
 *   0x0827cdd0  bl #0x81e4e00
 *   0x0827cdd4  ldr r3, [pc, #0x70]
 *   0x0827cdd6  ldrb r4, [r3]
 *   0x0827cdd8  cbnz r4, #0x827cde8
 *   0x0827cdda  ldr r0, [pc, #0x70]
 *   0x0827cddc  bl #0x81e4e00
 *   0x0827cde0  mov r0, r4
 *   0x0827cde2  add sp, #0xc
 *   0x0827cde4  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0827cde8  cbz r6, #0x827ce3a
 *   0x0827cdea  ldr r4, [r6, #4]
 *   0x0827cdec  ldr.w sb, [pc, #0x64]
 *   0x0827cdf0  add.w r5, r8, #2
 *   0x0827cdf4  movs r7, #0
 *   0x0827cdf6  cbnz r4, #0x827cdfe
 *   0x0827cdf8  strh.w r7, [r8]
 *   0x0827cdfc  b #0x827cde0
 *   0x0827cdfe  ldr r0, [r4, #0x10]
 *   0x0827ce00  bl #0x827a318
 *   0x0827ce04  mov r6, r0
 *   0x0827ce06  cbz r0, #0x827ce36
 *   0x0827ce08  ldrb r3, [r0]
 *   0x0827ce0a  cbnz r3, #0x827ce36
 *   0x0827ce0c  ldrh r1, [r0, #2]
 *   0x0827ce0e  mov r0, sb
 *   0x0827ce10  bl #0x81e4e00
 *   0x0827ce14  ldrh r3, [r6, #2]
 *   0x0827ce16  strh r3, [r5]
 *   0x0827ce18  ldrh r3, [r4, #0x14]
 *   0x0827ce1a  strh r3, [r5, #2]
 *   0x0827ce1c  ldrh r3, [r4, #0x16]
 *   0x0827ce1e  strh r3, [r5, #4]
 *   0x0827ce20  ldrh r3, [r4, #0x18]
 *   0x0827ce22  strh r3, [r5, #6]
 *   0x0827ce24  ldrh r3, [r4, #0x1a]
 *   0x0827ce26  strh r3, [r5, #8]
 *   0x0827ce28  ldrb r3, [r4, #0x1e]
 *   0x0827ce2a  strb r3, [r5, #0xa]
 *   0x0827ce2c  ldrb r3, [r4, #0x1f]
 *   0x0827ce2e  strb r3, [r5, #0xb]
 *   0x0827ce30  adds r7, #1
 *   0x0827ce32  adds r5, #0xc
 *   0x0827ce34  uxth r7, r7
 *   0x0827ce36  ldr r4, [r4]
 *   0x0827ce38  b #0x827cdf6
 *   0x0827ce3a  ldr r0, [pc, #0x14]
 *   0x0827ce3c  b #0x827cde2
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827cdac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0827cdac;
L0827cdac:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r0;
    r0 = r1;
    if (r1 != 0) goto L0827cdc8;
L0827cdb6:
    r2 = 0x060DBCFFu;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r3 = 0x0147u;
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 988));
L0827cdc8:
    r0 = ext_082752bc(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0832CB77u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r3 = 0x14241508u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r4 != 0) goto L0827cde8;
L0827cdda:
    r0 = 0x0832CB98u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
L0827cde0:
    r0 = r4;
L0827cde2:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827cde8:
    if (r6 == 0) goto L0827ce3a;
L0827cdea:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r9 = 0x0832CBD7u;
    r5 = r8 + 0x00000002u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827cdf6:
    if (r4 != 0) goto L0827cdfe;
L0827cdf8:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r7;
    goto L0827cde0;
L0827cdfe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = ext_0827a318(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L0827ce36;
L0827ce08:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 != 0) goto L0827ce36;
L0827ce0c:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r0 = r9;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r7 = r7 & 0xFFFFu;
L0827ce36:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0827cdf6;
L0827ce3a:
    r0 = 0x03FFFFF1u;
    goto L0827cde2;
    return r0;
}
