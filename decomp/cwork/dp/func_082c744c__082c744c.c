/*
 * func_082c744c — S865 CM4 image, flash 0x082C744C, 556 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c744c  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x082c7450  mov r5, r0
 *   0x082c7452  ldr r7, [pc, #0x224]
 *   0x082c7454  ldrb r3, [r0]
 *   0x082c7456  ldr r1, [pc, #0x224]
 *   0x082c7458  ldr r4, [r7]
 *   0x082c745a  sub sp, #0x14
 *   0x082c745c  movs r2, #1
 *   0x082c745e  movs r0, #0
 *   0x082c7460  bl #0x81fd344
 *   0x082c7464  ldrb r3, [r5]
 *   0x082c7466  add.w r6, r4, #0x2e8
 *   0x082c746a  cmp r3, #0xd
 *   0x082c746c  bhi.w #0x82c766a
 *   0x082c7470  tbh [pc, r3, lsl #1]
 *   0x082c7490  ldr r0, [r7]
 *   0x082c7492  bl #0x82c3890
 *   0x082c7496  cmp r0, #1
 *   0x082c7498  beq #0x82c749e
 *   0x082c749a  movs r0, #2
 *   0x082c749c  b #0x82c74de
 *   0x082c749e  movw r3, #0x502
 *   0x082c74a2  strh.w r3, [r4, #0xd0]
 *   0x082c74a6  ldrb.w r3, [r4, #0x228]
 *   0x082c74aa  cbz r3, #0x82c74b2
 *   0x082c74ac  movs r3, #7
 *   0x082c74ae  strb.w r3, [r4, #0xd1]
 *   0x082c74b2  ldrb r3, [r4, #5]
 *   0x082c74b4  clz r3, r3
 *   0x082c74b8  lsrs r3, r3, #5
 *   0x082c74ba  str r3, [sp]
 *   0x082c74bc  movs r2, #1
 *   0x082c74be  movs r3, #0x30
 *   0x082c74c0  mov r1, r5
 *   0x082c74c2  mov r0, r6
 *   0x082c74c4  bl #0x82d31c8
 *   0x082c74c8  ldrb.w r3, [r4, #0x1cd]
 *   0x082c74cc  cbnz r3, #0x82c74d4
 *   0x082c74ce  ldrb.w r3, [r4, #0x1d0]
 *   0x082c74d2  cbz r3, #0x82c74e4
 *   0x082c74d4  movs r0, #1
 *   0x082c74d6  movs r3, #0xb
 *   0x082c74d8  strb.w r0, [r4, #0xcd]
 *   0x082c74dc  strb r3, [r5]
 *   0x082c74de  add sp, #0x14
 *   0x082c74e0  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x082c74e4  movs r0, #1
 *   0x082c74e6  strb.w r3, [r4, #0xcd]
 *   0x082c74ea  strb r0, [r5]
 *   0x082c74ec  b #0x82c74de
 *   0x082c74ee  ldrb r3, [r4, #5]
 *   0x082c74f0  clz r3, r3
 *   0x082c74f4  lsrs r3, r3, #5
 *   0x082c74f6  str r3, [sp]
 *   0x082c74f8  movs r2, #0
 *   0x082c74fa  movs r3, #0xc
 *   0x082c74fc  mov r1, r5
 *   0x082c74fe  mov r0, r6
 *   0x082c7500  bl #0x82d31c8
 *   0x082c7504  movs r3, #2
 *   0x082c7506  strb r3, [r5]
 *   0x082c7508  movs r0, #1
 *   0x082c750a  b #0x82c74de
 *   0x082c750c  ldrb r3, [r4, #5]
 *   0x082c750e  clz r3, r3
 *   0x082c7512  lsrs r3, r3, #5
 *   0x082c7514  str r3, [sp]
 *   0x082c7516  movs r2, #1
 *   0x082c7518  movs r3, #0x53
 *   0x082c751a  mov r1, r5
 *   0x082c751c  mov r0, r6
 *   0x082c751e  bl #0x82d31c8
 *   0x082c7522  movs r3, #0xc
 *   0x082c7524  b #0x82c7506
 *   0x082c7526  ldrb.w r3, [r4, #0xcc]
 *   0x082c752a  cbnz r3, #0x82c7532
 *   0x082c752c  movs r3, #0xd
 *   0x082c752e  strb r3, [r5]
 *   0x082c7530  b #0x82c749a
 *   0x082c7532  movs r3, #9
 *   0x082c7534  b #0x82c752e
 *   0x082c7536  ldrb.w r3, [r4, #0xcc]
 *   0x082c753a  cmp r3, #0
 *   0x082c753c  bne #0x82c7532
 *   0x082c753e  movs r2, #2
 *   0x082c7540  mov r1, r5
 *   0x082c7542  mov r0, r6
 *   0x082c7544  bl #0x82d32dc
 *   0x082c7548  movs r3, #7
 *   0x082c754a  b #0x82c7506
 *   0x082c754c  movs r2, #0
 *   0x082c754e  movs r3, #2
 *   0x082c7550  str r2, [sp]
 *   0x082c7552  movs r1, #0x41
 *   0x082c7554  mov r0, r5
 *   0x082c7556  bl #0x82d3114
 *   0x082c755a  mov r0, r5
 *   0x082c755c  movs r2, #0x1b
 *   0x082c755e  movs r1, #0x7f
 *   0x082c7560  bl #0x82d312e
 *   0x082c7564  movs r3, #8
 *   0x082c7566  strb r3, [r5]
 *   0x082c7568  movs r0, #3
 *   0x082c756a  b #0x82c74de
 *   0x082c756c  ldr r0, [r7]
 *   0x082c756e  movs r3, #1
 *   0x082c7570  movs r2, #0x1b
 *   0x082c7572  movs r1, #0x7f
 *   0x082c7574  add.w r0, r0, #0x334
 *   0x082c7578  bl #0x82d2676
 *   0x082c757c  cbz r0, #0x82c7586
 *   0x082c757e  bl #0x8309150
 *   0x082c7582  movs r3, #0xa
 *   0x082c7584  b #0x82c752e
 *   0x082c7586  ldrb r3, [r4, #5]
 *   0x082c7588  clz r3, r3
 *   0x082c758c  lsrs r3, r3, #5
 *   0x082c758e  str r3, [sp]
 *   0x082c7590  movs r2, #1
 *   0x082c7592  movs r3, #0x32
 *   0x082c7594  mov r1, r5
 *   0x082c7596  mov r0, r6
 *   0x082c7598  bl #0x82d31c8
 *   0x082c759c  movs r3, #9
 *   0x082c759e  b #0x82c7506
 *   0x082c75a0  movs r1, #0x36
 *   0x082c75a2  movs r0, #7
 *   0x082c75a4  bl #0x82abd14
 *   0x082c75a8  mov r5, r0
 *   0x082c75aa  cmp r0, #0
 *   0x082c75ac  beq.w #0x82c749a
 *   0x082c75b0  ldrh r0, [r0]
 *   0x082c75b2  add r0, r5
 *   0x082c75b4  movs r3, #5
 *   0x082c75b6  movs r2, #6
 *   0x082c75b8  strb r3, [r0, #2]
 *   0x082c75ba  adds r1, r4, r2
 *   0x082c75bc  adds r0, #3
 *   0x082c75be  bl #0x8309de0
 *   0x082c75c2  mov r0, r5
 *   0x082c75c4  bl #0x82abc2c
 *   0x082c75c8  bl #0x82c38e0
 *   0x082c75cc  movs r0, #0
 *   0x082c75ce  b #0x82c74de
 *   0x082c75d0  movs r1, #0x36
 *   0x082c75d2  movs r0, #7
 *   0x082c75d4  bl #0x82abd14
 *   0x082c75d8  mov r5, r0
 *   0x082c75da  cmp r0, #0
 *   0x082c75dc  beq.w #0x82c749a
 *   0x082c75e0  ldrh r6, [r0]
 *   0x082c75e2  ldrb.w r3, [r4, #0xcc]
 *   0x082c75e6  add r6, r0
 *   0x082c75e8  adds r7, r4, #6
 *   0x082c75ea  cbnz r3, #0x82c765e
 *   0x082c75ec  strb r3, [r6, #2]
 *   0x082c75ee  ldrb.w r3, [r4, #0x228]
 *   0x082c75f2  ldrb.w ip, [r4, #5]
 *   0x082c75f6  ldr.w sb, [pc, #0x90]
 *   0x082c75fa  cmp r3, #1
 *   0x082c75fc  ite eq
 *   0x082c75fe  movs r3, #2
 *   0x082c7600  movs r3, #1
 *   0x082c7602  add.w r8, r4, #0xd4
 *   0x082c7606  add.w r1, r4, #0x124
 *   0x082c760a  add.w r2, r4, #0x154
 *   0x082c760e  add.w r0, r4, #0x164
 *   0x082c7612  str r3, [sp, #8]
 *   0x082c7614  cmp.w ip, #0
 *   0x082c7618  bne #0x82c7644
 *   0x082c761a  mov r3, r2
 *   0x082c761c  strd sb, r7, [sp]
 *   0x082c7620  mov r2, r0
 *   0x082c7622  mov r0, r8
 *   0x082c7624  bl #0x82c3988
 *   0x082c7628  ldrb.w r3, [r4, #0x228]
 *   0x082c762c  cbz r3, #0x82c763c
 *   0x082c762e  mov r3, r7
 *   0x082c7630  mov r2, sb
 *   0x082c7632  mov r1, r8
 *   0x082c7634  addw r0, r4, #0x1ef
 *   0x082c7638  bl #0x82c3c08
 *   0x082c763c  movs r2, #6
 *   0x082c763e  mov r1, r7
 *   0x082c7640  adds r0, r6, #3
 *   0x082c7642  b #0x82c75be
 *   0x082c7644  mov r3, r0
 *   0x082c7646  strd r7, sb, [sp]
 *   0x082c764a  mov r0, r8
 *   0x082c764c  bl #0x82c3988
 *   0x082c7650  ldrb.w r3, [r4, #0x228]
 *   0x082c7654  cmp r3, #0
 *   0x082c7656  beq #0x82c763c
 *   0x082c7658  mov r3, sb
 *   0x082c765a  mov r2, r7
 *   0x082c765c  b #0x82c7632
 *   0x082c765e  movs r3, #0
 *   0x082c7660  strb.w r3, [r4, #0xd0]
 *   0x082c7664  movs r3, #5
 *   0x082c7666  strb r3, [r6, #2]
 *   0x082c7668  b #0x82c763c
 *   0x082c766a  ldr r1, [pc, #0x14]
 *   0x082c766c  ldr r0, [pc, #0x14]
 *   0x082c766e  movw r2, #0x1f59
 *   0x082c7672  bl #0x8267dd4
 *   0x082c7676  b #0x82c7508
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c38e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3c08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2676(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d312e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_082c744c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c744c;
L082c744c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x0605AB9Du;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r4 + 0x000002E8u;
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c766a;
L082c7470:
    switch (r3) {
    case 0: goto L082c7490;
    case 1: goto L082c74ee;
    case 2: goto L082c7536;
    case 3: goto L082c766a;
    case 4: goto L082c766a;
    case 5: goto L082c766a;
    case 6: goto L082c766a;
    case 7: goto L082c754c;
    case 8: goto L082c756c;
    case 9: goto L082c75d0;
    case 10: goto L082c75a0;
    case 11: goto L082c750c;
    case 12: goto L082c7526;
    case 13: goto L082c754c;
    default: return r0; }
L082c7490:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_082c3890(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c749e;
L082c749a:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c74de;
L082c749e:
    r3 = 0x0502u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 208)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    if (r3 == 0) goto L082c74b2;
L082c74ac:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 209)) = (uint8_t)r3;
L082c74b2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000030u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 461));
    if (r3 != 0) goto L082c74d4;
L082c74ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 464));
    if (r3 == 0) goto L082c74e4;
L082c74d4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 205)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c74de:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c74e4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 205)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r0;
    goto L082c74de;
L082c74ee:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c7506:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c7508:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c74de;
L082c750c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000053u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c7506;
L082c7526:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 204));
    if (r3 != 0) goto L082c7532;
L082c752c:
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c752e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c749a;
L082c7532:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c752e;
L082c7536:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 204));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c7532;
L082c753e:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c7506;
L082c754c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r0 = r5;
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d312e(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c74de;
L082c756c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2676(r0, r1, r2, r3);
    if (r0 == 0) goto L082c7586;
L082c757e:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c752e;
L082c7586:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000032u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c7506;
L082c75a0:
    r1 = 0x00000036u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c749a;
L082c75b0:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = r0 + r5;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082c75be:
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = ext_082c38e0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c74de;
L082c75d0:
    r1 = 0x00000036u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c749a;
L082c75e0:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 204));
    r6 = r6 + r0;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    if (r3 != 0) goto L082c765e;
L082c75ec:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r9 = 0x14242F14u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000002u;
    }
    if (!fZ) {
        r3 = 0x00000001u;
    }
    r8 = r4 + 0x000000D4u;
    r1 = r4 + 0x00000124u;
    r2 = r4 + 0x00000154u;
    r0 = r4 + 0x00000164u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c7644;
L082c761a:
    r3 = r2;
    *(volatile uint32_t *)((_frame + 976)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r7;
    r2 = r0;
    r0 = r8;
    r0 = ext_082c3988(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    if (r3 == 0) goto L082c763c;
L082c762e:
    r3 = r7;
    r2 = r9;
L082c7632:
    r1 = r8;
    r0 = r4 + 0x000001EFu;
    r0 = ext_082c3c08(r0, r1, r2, r3);
L082c763c:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    { uint64_t _s = (uint64_t)(r6) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L082c75be;
L082c7644:
    r3 = r0;
    *(volatile uint32_t *)((_frame + 976)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r9;
    r0 = r8;
    r0 = ext_082c3988(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c763c;
L082c7658:
    r3 = r9;
    r2 = r7;
    goto L082c7632;
L082c765e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 208)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r3;
    goto L082c763c;
L082c766a:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x1F59u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c7508;
    return r0;
}
