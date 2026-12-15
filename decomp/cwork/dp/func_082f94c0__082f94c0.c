/*
 * func_082f94c0 — S865 CM4 image, flash 0x082F94C0, 536 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082f94c0  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082f94c4  ldrb r3, [r1]
 *   0x082f94c6  cmp r3, #1
 *   0x082f94c8  sub sp, #0x24
 *   0x082f94ca  mov r7, r0
 *   0x082f94cc  mov r6, r1
 *   0x082f94ce  bne #0x82f9580
 *   0x082f94d0  ldrh r3, [r1, #0x14]
 *   0x082f94d2  cmp r3, #0x10
 *   0x082f94d4  bne #0x82f94dc
 *   0x082f94d6  ldr r3, [r1, #0x24]
 *   0x082f94d8  cmp r3, #0
 *   0x082f94da  bne #0x82f955e
 *   0x082f94dc  mov r1, r6
 *   0x082f94de  mov r0, r7
 *   0x082f94e0  bl #0x82f7fec
 *   0x082f94e4  mov r4, r0
 *   0x082f94e6  b #0x82f9556
 *   0x082f94e8  adds r4, #1
 *   0x082f94ea  movs r0, #0x64
 *   0x082f94ec  uxtb r4, r4
 *   0x082f94ee  bl #0x8309510
 *   0x082f94f2  mul r3, r4, sb
 *   0x082f94f6  movs r2, #1
 *   0x082f94f8  mov r1, sl
 *   0x082f94fa  mov r0, r5
 *   0x082f94fc  bl #0x8235900
 *   0x082f9500  cmp r4, #5
 *   0x082f9502  bls #0x82f950a
 *   0x082f9504  movs r3, #1
 *   0x082f9506  strb.w r3, [r8, #0x68]
 *   0x082f950a  ldrb.w r5, [r8, #0x68]
 *   0x082f950e  cmp r5, #0
 *   0x082f9510  beq #0x82f94e8
 *   0x082f9512  add r0, sp, #0x14
 *   0x082f9514  bl #0x8309fb0
 *   0x082f9518  movs r3, #0
 *   0x082f951a  add r1, sp, #0x18
 *   0x082f951c  movs r0, #1
 *   0x082f951e  str r3, [sp, #0x18]
 *   0x082f9520  bl #0x830a0c0
 *   0x082f9524  ldr r3, [sp, #0x18]
 *   0x082f9526  ldr r5, [r6, #0x24]
 *   0x082f9528  ldr r0, [sp, #0x14]
 *   0x082f952a  subs r5, r5, r3
 *   0x082f952c  ldr r3, [pc, #0x1a8]
 *   0x082f952e  cmp r5, r3
 *   0x082f9530  it hi
 *   0x082f9532  movs r5, #0
 *   0x082f9534  bl #0x830a390
 *   0x082f9538  cbnz r5, #0x82f956e
 *   0x082f953a  mov r1, r6
 *   0x082f953c  mov r0, r7
 *   0x082f953e  bl #0x82f7fec
 *   0x082f9542  ldr r3, [sp, #0x18]
 *   0x082f9544  str r3, [sp]
 *   0x082f9546  mov r4, r0
 *   0x082f9548  ldr r3, [r6, #0x24]
 *   0x082f954a  ldr r1, [pc, #0x190]
 *   0x082f954c  str r5, [sp, #4]
 *   0x082f954e  movs r2, #3
 *   0x082f9550  movs r0, #0
 *   0x082f9552  bl #0x8235900
 *   0x082f9556  mov r0, r4
 *   0x082f9558  add sp, #0x24
 *   0x082f955a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082f955e  ldr.w r8, [pc, #0x180]
 *   0x082f9562  ldr.w sl, [pc, #0x188]
 *   0x082f9566  movs r4, #0
 *   0x082f9568  mov.w sb, #0x64
 *   0x082f956c  b #0x82f950a
 *   0x082f956e  mov r2, r6
 *   0x082f9570  mov r1, r7
 *   0x082f9572  mov.w r0, #0x3e8
 *   0x082f9576  sdiv r0, r5, r0
 *   0x082f957a  bl #0x82f9230
 *   0x082f957e  b #0x82f9542
 *   0x082f9580  ldr r4, [pc, #0x15c]
 *   0x082f9582  ldrb r3, [r4, #3]
 *   0x082f9584  cmp r3, #1
 *   0x082f9586  bne #0x82f94dc
 *   0x082f9588  ldrh r3, [r4, #4]
 *   0x082f958a  cbz r3, #0x82f9604
 *   0x082f958c  bl #0x81fdb78
 *   0x082f9590  cmp r0, #1
 *   0x082f9592  bne #0x82f9604
 *   0x082f9594  ldr.w sl, [pc, #0x154]
 *   0x082f9598  ldr.w fp, [pc, #0x154]
 *   0x082f959c  movs r5, #0
 *   0x082f959e  mov.w sb, #0x64
 *   0x082f95a2  b #0x82f95d0
 *   0x082f95a4  adds r5, #1
 *   0x082f95a6  movs r0, #0x64
 *   0x082f95a8  uxtb r5, r5
 *   0x082f95aa  bl #0x8309510
 *   0x082f95ae  mul r3, r5, sb
 *   0x082f95b2  movs r2, #1
 *   0x082f95b4  mov r1, sl
 *   0x082f95b6  mov r0, r8
 *   0x082f95b8  bl #0x8235900
 *   0x082f95bc  cmp r5, #5
 *   0x082f95be  bls #0x82f95d0
 *   0x082f95c0  mov r2, r8
 *   0x082f95c2  mov r1, fp
 *   0x082f95c4  mov r0, r8
 *   0x082f95c6  bl #0x8235958
 *   0x082f95ca  movs r3, #1
 *   0x082f95cc  strb.w r3, [r4, #0x68]
 *   0x082f95d0  ldrb.w r8, [r4, #0x68]
 *   0x082f95d4  cmp.w r8, #0
 *   0x082f95d8  beq #0x82f95a4
 *   0x082f95da  ldr r1, [pc, #0x108]
 *   0x082f95dc  movs r3, #0x3c
 *   0x082f95de  movs r2, #1
 *   0x082f95e0  movs r0, #0
 *   0x082f95e2  bl #0x8235900
 *   0x082f95e6  movs r3, #0
 *   0x082f95e8  mov r2, r6
 *   0x082f95ea  mov r1, r7
 *   0x082f95ec  mov r0, r3
 *   0x082f95ee  bl #0x82f93f4
 *   0x082f95f2  mov r2, r6
 *   0x082f95f4  mov r4, r0
 *   0x082f95f6  mov r1, r7
 *   0x082f95f8  movs r0, #0x3c
 *   0x082f95fa  bl #0x82f9230
 *   0x082f95fe  orrs r0, r4
 *   0x082f9600  sxtb r4, r0
 *   0x082f9602  b #0x82f9556
 *   0x082f9604  ldrh r3, [r4, #4]
 *   0x082f9606  cmp r3, #0
 *   0x082f9608  bne #0x82f96be
 *   0x082f960a  add r4, sp, #0x18
 *   0x082f960c  mov r2, r3
 *   0x082f960e  mov r1, r3
 *   0x082f9610  mov r0, r4
 *   0x082f9612  str r3, [sp, #0xc]
 *   0x082f9614  bl #0x820e03c
 *   0x082f9618  ldm.w r4, {r0, r1}
 *   0x082f961c  ldr r3, [sp, #0xc]
 *   0x082f961e  ldr r2, [pc, #0xc8]
 *   0x082f9620  stm.w r2, {r0, r1}
 *   0x082f9624  mov r1, r7
 *   0x082f9626  mov r2, r6
 *   0x082f9628  mov r0, r3
 *   0x082f962a  bl #0x82f93f4
 *   0x082f962e  mov r1, r6
 *   0x082f9630  mov r4, r0
 *   0x082f9632  mov r0, r7
 *   0x082f9634  bl #0x82f7fec
 *   0x082f9638  b #0x82f95fe
 *   0x082f963a  adds r5, #1
 *   0x082f963c  movs r0, #0x64
 *   0x082f963e  uxtb r5, r5
 *   0x082f9640  bl #0x8309510
 *   0x082f9644  mul r3, r5, sb
 *   0x082f9648  movs r2, #1
 *   0x082f964a  mov r1, fp
 *   0x082f964c  mov r0, r8
 *   0x082f964e  bl #0x8235900
 *   0x082f9652  cmp r5, #5
 *   0x082f9654  bls #0x82f965a
 *   0x082f9656  strb.w sl, [r4, #0x68]
 *   0x082f965a  ldrb.w r8, [r4, #0x68]
 *   0x082f965e  cmp.w r8, #0
 *   0x082f9662  beq #0x82f963a
 *   0x082f9664  ldrh r2, [r4, #4]
 *   0x082f9666  add.w r8, sp, #0x18
 *   0x082f966a  mov.w sl, #0x3e8
 *   0x082f966e  mul r2, sl, r2
 *   0x082f9672  movs r1, #0
 *   0x082f9674  mov r0, r8
 *   0x082f9676  bl #0x820e03c
 *   0x082f967a  mov sb, r0
 *   0x082f967c  ldm.w r8, {r0, r1}
 *   0x082f9680  ldr r3, [pc, #0x64]
 *   0x082f9682  ldrh r4, [r4, #4]
 *   0x082f9684  stm.w r3, {r0, r1}
 *   0x082f9688  movs r3, #0
 *   0x082f968a  subs r0, r4, r3
 *   0x082f968c  mov r2, r6
 *   0x082f968e  mov r1, r7
 *   0x082f9690  it ne
 *   0x082f9692  movs r0, #1
 *   0x082f9694  bl #0x82f93f4
 *   0x082f9698  mov r5, r0
 *   0x082f969a  cmp.w sb, #0
 *   0x082f969e  bne #0x82f96ce
 *   0x082f96a0  add r2, sp, #0x14
 *   0x082f96a2  mov r1, sb
 *   0x082f96a4  mov r0, r8
 *   0x082f96a6  bl #0x820e0c0
 *   0x082f96aa  cbnz r0, #0x82f96ce
 *   0x082f96ac  ldr r0, [sp, #0x14]
 *   0x082f96ae  sdiv r0, r0, sl
 *   0x082f96b2  mov r2, r6
 *   0x082f96b4  mov r1, r7
 *   0x082f96b6  bl #0x82f9230
 *   0x082f96ba  orrs r0, r5
 *   0x082f96bc  b #0x82f9600
 *   0x082f96be  ldr.w fp, [pc, #0x2c]
 *   0x082f96c2  movs r5, #0
 *   0x082f96c4  mov.w sb, #0x64
 *   0x082f96c8  mov.w sl, #1
 *   0x082f96cc  b #0x82f965a
 *   0x082f96ce  mov r1, r6
 *   0x082f96d0  mov r0, r7
 *   0x082f96d2  bl #0x82f7fec
 *   0x082f96d6  b #0x82f96ba
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f7fec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f93f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082f94c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f94c0;
L082f94c0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r6 = r1;
    if (!fZ) goto L082f9580;
L082f94d0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f94dc;
L082f94d6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f955e;
L082f94dc:
    r1 = r6;
    r0 = r7;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    r4 = r0;
    goto L082f9556;
L082f94e8:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 & 0xFFu;
    r0 = ext_08309510(r0, r1, r2, r3);
    r3 = r4 * r9;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r5;
    r0 = ext_08235900(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082f950a;
L082f9504:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 104)) = (uint8_t)r3;
L082f950a:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 104));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f94e8;
L082f9512:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r0 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = 0x000F4240u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r5 = 0x00000000u;
    }
    r0 = ext_0830a390(r0, r1, r2, r3);
    if (r5 != 0) goto L082f956e;
L082f953a:
    r1 = r6;
    r0 = r7;
    r0 = ext_082f7fec(r0, r1, r2, r3);
L082f9542:
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r4 = r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r1 = 0x06096654u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
L082f9556:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f955e:
    r8 = 0x142470A4u;
    r10 = 0x06098860u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000064u;
    goto L082f950a;
L082f956e:
    r2 = r6;
    r1 = r7;
    r0 = 0x000003E8u;
    r0 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r5 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r5 / (int32_t)r0);
    r0 = ext_082f9230(r0, r1, r2, r3);
    goto L082f9542;
L082f9580:
    r4 = 0x142470A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f94dc;
L082f9588:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 == 0) goto L082f9604;
L082f958c:
    r0 = ext_081fdb78(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f9604;
L082f9594:
    r10 = 0x06098860u;
    r11 = 0x0609881Cu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000064u;
    goto L082f95d0;
L082f95a4:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 & 0xFFu;
    r0 = ext_08309510(r0, r1, r2, r3);
    r3 = r5 * r9;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r8;
    r0 = ext_08235900(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082f95d0;
L082f95c0:
    r2 = r8;
    r1 = r11;
    r0 = r8;
    r0 = ext_08235958(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint8_t)r3;
L082f95d0:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f95a4;
L082f95da:
    r1 = 0x060988A9u;
    r3 = 0x0000003Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = r7;
    r0 = r3;
    r0 = ext_082f93f4(r0, r1, r2, r3);
    r2 = r6;
    r4 = r0;
    r1 = r7;
    r0 = 0x0000003Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f9230(r0, r1, r2, r3);
L082f95fe:
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082f9600:
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082f9556;
L082f9604:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f96be;
L082f960a:
    r4 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r2 = r3;
    r1 = r3;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_0820e03c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r3 = *(volatile uint32_t *)((_frame + 964));
    r2 = 0x142470ACu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r1 = r7;
    r2 = r6;
    r0 = r3;
    r0 = ext_082f93f4(r0, r1, r2, r3);
    r1 = r6;
    r4 = r0;
    r0 = r7;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    goto L082f95fe;
L082f963a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 & 0xFFu;
    r0 = ext_08309510(r0, r1, r2, r3);
    r3 = r5 * r9;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = r8;
    r0 = ext_08235900(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082f965a;
L082f9656:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint8_t)r10;
L082f965a:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f963a;
L082f9664:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r8 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r10 = 0x000003E8u;
    r2 = r10 * r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_0820e03c(r0, r1, r2, r3);
    r9 = r0;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 4);
    r3 = 0x142470ACu;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r6;
    r1 = r7;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    r0 = ext_082f93f4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f96ce;
L082f96a0:
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r1 = r9;
    r0 = r8;
    r0 = ext_0820e0c0(r0, r1, r2, r3);
    if (r0 != 0) goto L082f96ce;
L082f96ac:
    r0 = *(volatile uint32_t *)((_frame + 972));
    r0 = (uint32_t)(r10 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r10 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r10);
    r2 = r6;
    r1 = r7;
    r0 = ext_082f9230(r0, r1, r2, r3);
L082f96ba:
    r0 = (r0 | r5);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f9600;
L082f96be:
    r11 = 0x06098860u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000064u;
    r10 = 0x00000001u;
    goto L082f965a;
L082f96ce:
    r1 = r6;
    r0 = r7;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    goto L082f96ba;
    return r0;
}
