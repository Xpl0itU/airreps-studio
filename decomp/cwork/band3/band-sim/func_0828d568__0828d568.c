/*
 * func_0828d568 — S865 CM4 image, flash 0x0828D568, 230 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0828d568  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x0828d56a  mov r4, r0
 *   0x0828d56c  mov r6, r2
 *   0x0828d56e  mov r5, r1
 *   0x0828d570  cbnz r1, #0x828d580
 *   0x0828d572  ldr r2, [pc, #0xdc]
 *   0x0828d574  movs r3, #0x5b
 *   0x0828d576  add.w r1, r2, #0x52
 *   0x0828d57a  mov r0, r5
 *   0x0828d57c  bl #0x81fc7fc
 *   0x0828d580  ldr r1, [pc, #0xd0]
 *   0x0828d582  ldr r0, [pc, #0xd4]
 *   0x0828d584  mov r3, r4
 *   0x0828d586  movs r2, #1
 *   0x0828d588  bl #0x81fc2e4
 *   0x0828d58c  cmp r4, #0x40
 *   0x0828d58e  bne #0x828d5c8
 *   0x0828d590  ldr r1, [pc, #0xc8]
 *   0x0828d592  mov r0, r5
 *   0x0828d594  bl #0x8285900
 *   0x0828d598  mov r4, r0
 *   0x0828d59a  cbnz r0, #0x828d5a8
 *   0x0828d59c  ldr r2, [pc, #0xc0]
 *   0x0828d59e  movs r3, #0x5f
 *   0x0828d5a0  add.w r1, r2, #0x52
 *   0x0828d5a4  bl #0x81fc7fc
 *   0x0828d5a8  ldr r1, [pc, #0xb8]
 *   0x0828d5aa  ldr r0, [pc, #0xac]
 *   0x0828d5ac  mov r3, r4
 *   0x0828d5ae  movs r2, #1
 *   0x0828d5b0  bl #0x81fc2e4
 *   0x0828d5b4  movs r3, #0
 *   0x0828d5b6  str r4, [sp]
 *   0x0828d5b8  str r3, [r4, #0x30]
 *   0x0828d5ba  mov r1, sp
 *   0x0828d5bc  movs r0, #0x40
 *   0x0828d5be  bl #0x8287984
 *   0x0828d5c2  mov r0, r4
 *   0x0828d5c4  add sp, #0x10
 *   0x0828d5c6  pop {r4, r5, r6, pc}
 *   0x0828d5c8  cmp r4, #0x20
 *   0x0828d5ca  bne #0x828d630
 *   0x0828d5cc  ldr r1, [pc, #0x98]
 *   0x0828d5ce  movs r2, #0x66
 *   0x0828d5d0  movs r0, #0xe
 *   0x0828d5d2  bl #0x82828f4
 *   0x0828d5d6  mov r4, r0
 *   0x0828d5d8  cbz r0, #0x828d624
 *   0x0828d5da  cbnz r6, #0x828d5ea
 *   0x0828d5dc  ldr r2, [pc, #0x8c]
 *   0x0828d5de  movs r3, #0x6a
 *   0x0828d5e0  add.w r1, r2, #0x52
 *   0x0828d5e4  mov r0, r6
 *   0x0828d5e6  bl #0x81fc7fc
 *   0x0828d5ea  ldr.w r3, [r6, #7]
 *   0x0828d5ee  ldr r1, [pc, #0x80]
 *   0x0828d5f0  ldr r0, [pc, #0x64]
 *   0x0828d5f2  str r3, [r4, #0x30]
 *   0x0828d5f4  movs r2, #1
 *   0x0828d5f6  bl #0x81fc2e4
 *   0x0828d5fa  mov r0, r5
 *   0x0828d5fc  bl #0x82752d4
 *   0x0828d600  bl #0x8276b14
 *   0x0828d604  cbz r0, #0x828d608
 *   0x0828d606  strh r0, [r4, #0x2c]
 *   0x0828d608  ldrh r3, [r4, #0x2c]
 *   0x0828d60a  ldr r1, [pc, #0x68]
 *   0x0828d60c  ldr r0, [pc, #0x48]
 *   0x0828d60e  movs r2, #1
 *   0x0828d610  bl #0x81fc2e4
 *   0x0828d614  ldr r3, [pc, #0x44]
 *   0x0828d616  str r5, [sp, #4]
 *   0x0828d618  str r3, [sp, #8]
 *   0x0828d61a  str r4, [sp]
 *   0x0828d61c  str r6, [sp, #0xc]
 *   0x0828d61e  mov r1, sp
 *   0x0828d620  movs r0, #0x20
 *   0x0828d622  b #0x828d5be
 *   0x0828d624  mov r2, r0
 *   0x0828d626  ldr r1, [pc, #0x50]
 *   0x0828d628  ldr r0, [pc, #0x2c]
 *   0x0828d62a  bl #0x81fc2e4
 *   0x0828d62e  b #0x828d5c2
 *   0x0828d630  mov r3, r4
 *   0x0828d632  ldr r1, [pc, #0x48]
 *   0x0828d634  ldr r0, [pc, #0x20]
 *   0x0828d636  movs r2, #1
 *   0x0828d638  bl #0x81fc2e4
 *   0x0828d63c  ldr r2, [pc, #0x40]
 *   0x0828d63e  movs r3, #0x7f
 *   0x0828d640  add.w r1, r2, #0x52
 *   0x0828d644  movs r0, #0
 *   0x0828d646  bl #0x81fc7fc
 *   0x0828d64a  movs r4, #0
 *   0x0828d64c  b #0x828d5c2
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08276b14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828d568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828d568;
L0828d568:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r6 = r2;
    r5 = r1;
    if (r1 != 0) goto L0828d580;
L0828d572:
    r2 = 0x060E246Bu;
    r3 = 0x0000005Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828d580:
    r1 = 0x0602E421u;
    r0 = 0x0832DCA7u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000040u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828d5c8;
L0828d590:
    r1 = 0x0828CD15u;
    r0 = r5;
    r0 = ext_08285900(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828d5a8;
L0828d59c:
    r2 = 0x060E24D8u;
    r3 = 0x0000005Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828d5a8:
    r1 = 0x0602E3ECu;
    r0 = 0x0832DCA7u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828d5be:
    r0 = ext_08287984(r0, r1, r2, r3);
L0828d5c2:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828d5c8:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828d630;
L0828d5cc:
    r1 = 0x0832DD58u;
    r2 = 0x00000066u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828d624;
L0828d5da:
    if (r6 != 0) goto L0828d5ea;
L0828d5dc:
    r2 = 0x060E2550u;
    r3 = 0x0000006Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828d5ea:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r1 = 0x0602E3B9u;
    r0 = 0x0832DCA7u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082752d4(r0, r1, r2, r3);
    r0 = ext_08276b14(r0, r1, r2, r3);
    if (r0 == 0) goto L0828d608;
L0828d606:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint16_t)r0;
L0828d608:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r1 = 0x0602E385u;
    r0 = 0x0832DCA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0828CD15u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828d5be;
L0828d624:
    r2 = r0;
    r1 = 0x0602E337u;
    r0 = 0x0832DCA7u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0828d5c2;
L0828d630:
    r3 = r4;
    r1 = 0x0602E303u;
    r0 = 0x0832DCA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x060E25B7u;
    r3 = 0x0000007Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828d5c2;
    return r0;
}
