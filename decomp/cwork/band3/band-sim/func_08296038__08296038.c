/*
 * func_08296038 — S865 CM4 image, flash 0x08296038, 294 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08296038  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0829603c  ldr r6, [pc, #0x120]
 *   0x0829603e  movs r3, #0
 *   0x08296040  sub sp, #0x20
 *   0x08296042  strd r3, r3, [sp, #0x10]
 *   0x08296046  strd r3, r3, [sp, #0x18]
 *   0x0829604a  ldrb r3, [r6, #8]
 *   0x0829604c  mov r5, r0
 *   0x0829604e  mov r7, r1
 *   0x08296050  cmp r3, #0
 *   0x08296052  beq #0x82960f6
 *   0x08296054  mov r2, r0
 *   0x08296056  ldr r1, [pc, #0x10c]
 *   0x08296058  ldr r0, [r6]
 *   0x0829605a  bl #0x8281ef2
 *   0x0829605e  ldrh r3, [r5, #0x14]
 *   0x08296060  str r0, [sp]
 *   0x08296062  strd r7, r3, [sp, #4]
 *   0x08296066  movs r2, #4
 *   0x08296068  mov r3, r5
 *   0x0829606a  ldr r1, [pc, #0xfc]
 *   0x0829606c  mov r4, r0
 *   0x0829606e  ldr r0, [pc, #0xfc]
 *   0x08296070  bl #0x81fc310
 *   0x08296074  ldrh r3, [r5, #0x14]
 *   0x08296076  bic r2, r3, #0x3000
 *   0x0829607a  cmp.w r2, #0x8000
 *   0x0829607e  beq #0x8296086
 *   0x08296080  cmp.w r3, #0xc000
 *   0x08296084  bne #0x8296150
 *   0x08296086  cbz r7, #0x82960d2
 *   0x08296088  movs r4, #0
 *   0x0829608a  add.w r3, r5, #0x23
 *   0x0829608e  ldr r0, [pc, #0xe0]
 *   0x08296090  str r4, [sp, #0x10]
 *   0x08296092  str r3, [sp, #0x14]
 *   0x08296094  add r2, sp, #0x10
 *   0x08296096  mov.w r8, #0
 *   0x0829609a  cbz r4, #0x82960a2
 *   0x0829609c  mov r1, r7
 *   0x0829609e  bl #0x81fd558
 *   0x082960a2  cmp.w r8, #0
 *   0x082960a6  beq #0x82960f6
 *   0x082960a8  cbz r4, #0x82960f6
 *   0x082960aa  mov r0, r4
 *   0x082960ac  bl #0x8295ff8
 *   0x082960b0  ldr r0, [r6, #4]
 *   0x082960b2  movs r4, #0
 *   0x082960b4  strb r4, [r6, #9]
 *   0x082960b6  cbz r0, #0x82960be
 *   0x082960b8  bl #0x826be5c
 *   0x082960bc  str r4, [r6, #4]
 *   0x082960be  mov r0, r5
 *   0x082960c0  bl #0x82953fc
 *   0x082960c4  cbnz r0, #0x82960f6
 *   0x082960c6  ldrb r3, [r6, #0x10]
 *   0x082960c8  cmp r3, #1
 *   0x082960ca  bne #0x82960f6
 *   0x082960cc  bl #0x82954b4
 *   0x082960d0  b #0x82960f6
 *   0x082960d2  cbnz r4, #0x8296108
 *   0x082960d4  bl #0x82953b0
 *   0x082960d8  mov r4, r0
 *   0x082960da  cbnz r0, #0x82960fc
 *   0x082960dc  mov r2, r0
 *   0x082960de  ldr r1, [pc, #0x94]
 *   0x082960e0  ldr r0, [pc, #0x88]
 *   0x082960e2  bl #0x81fc310
 *   0x082960e6  ldr r2, [pc, #0x90]
 *   0x082960e8  movw r3, #0x2c9
 *   0x082960ec  add.w r1, r2, #0x5e
 *   0x082960f0  mov r0, r4
 *   0x082960f2  bl #0x81fc7fc
 *   0x082960f6  add sp, #0x20
 *   0x082960f8  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082960fc  str r5, [r0, #4]
 *   0x082960fe  mov r1, r0
 *   0x08296100  movs r2, #1
 *   0x08296102  ldr r0, [pc, #0x5c]
 *   0x08296104  bl #0x8281ea4
 *   0x08296108  ldr r0, [r4, #4]
 *   0x0829610a  bl #0x82953fc
 *   0x0829610e  cbnz r0, #0x8296118
 *   0x08296110  ldrb r3, [r6, #8]
 *   0x08296112  ands r8, r3, #0x10
 *   0x08296116  beq #0x829612a
 *   0x08296118  ldrb r3, [r4, #0xd]
 *   0x0829611a  cmp r3, #0
 *   0x0829611c  bne #0x829608a
 *   0x0829611e  ldr r0, [r4, #4]
 *   0x08296120  bl #0x82751e4
 *   0x08296124  movs r3, #1
 *   0x08296126  strb r3, [r4, #0xd]
 *   0x08296128  b #0x829608a
 *   0x0829612a  cmp r3, #0x40
 *   0x0829612c  bne #0x829608a
 *   0x0829612e  ldrh r3, [r5, #0x14]
 *   0x08296130  cmp.w r3, #0x8000
 *   0x08296134  beq #0x8296118
 *   0x08296136  cmp.w r3, #0xa000
 *   0x0829613a  blo #0x8296088
 *   0x0829613c  ldrb r3, [r4, #0xd]
 *   0x0829613e  cmp r3, #1
 *   0x08296140  bne #0x8296088
 *   0x08296142  ldr r0, [r4, #4]
 *   0x08296144  bl #0x827522c
 *   0x08296148  strb.w r8, [r4, #0xd]
 *   0x0829614c  mov r4, r8
 *   0x0829614e  b #0x829608a
 *   0x08296150  strd r4, r7, [sp, #0x18]
 *   0x08296154  ldr r0, [pc, #0x24]
 *   0x08296156  add r2, sp, #0x18
 *   0x08296158  mov.w r8, #1
 *   0x0829615c  b #0x829609a
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082751e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827522c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082954b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295ff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08296038(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296038;
L08296038:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1424193Cu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = r0;
    r7 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082960f6;
L08296054:
    r2 = r0;
    r1 = 0x082950E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 972)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = 0x060312C9u;
    r4 = r0;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = (r3 & ~0x00003000u);
    { int64_t _d = (int64_t)(r2) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00008000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08296086;
L08296080:
    { int64_t _d = (int64_t)(r3) - (0x0000C000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000C000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296150;
L08296086:
    if (r7 == 0) goto L082960d2;
L08296088:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829608a:
    r3 = r5 + 0x00000023u;
    r0 = 0x50000001u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r8 = 0x00000000u;
L0829609a:
    if (r4 == 0) goto L082960a2;
L0829609c:
    r1 = r7;
    r0 = ext_081fd558(r0, r1, r2, r3);
L082960a2:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082960f6;
L082960a8:
    if (r4 == 0) goto L082960f6;
L082960aa:
    r0 = r4;
    r0 = ext_08295ff8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r4;
    if (r0 == 0) goto L082960be;
L082960b8:
    r0 = ext_0826be5c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r4;
L082960be:
    r0 = r5;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L082960f6;
L082960c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082960f6;
L082960cc:
    r0 = ext_082954b4(r0, r1, r2, r3);
    goto L082960f6;
L082960d2:
    if (r4 != 0) goto L08296108;
L082960d4:
    r0 = ext_082953b0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082960fc;
L082960dc:
    r2 = r0;
    r1 = 0x0603127Au;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r2 = 0x060E320Du;
    r3 = 0x02C9u;
    r1 = r2 + 0x0000005Eu;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082960f6:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082960fc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r5;
    r1 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1424193Cu;
    r0 = ext_08281ea4(r0, r1, r2, r3);
L08296108:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L08296118;
L08296110:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r8 = (r3 & 0x00000010u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829612a;
L08296118:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829608a;
L0829611e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082751e4(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    goto L0829608a;
L0829612a:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829608a;
L0829612e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00008000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08296118;
L08296136:
    { int64_t _d = (int64_t)(r3) - (0x0000A000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000A000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08296088;
L0829613c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296088;
L08296142:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_0827522c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r8;
    r4 = r8;
    goto L0829608a;
L08296150:
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r7;
    r0 = 0x50000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r8 = 0x00000001u;
    goto L0829609a;
    return r0;
}
