/*
 * fn_082ac3b4 — S865 CM4 image, flash 0x082AC3B4, 9218 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac3b4  mov r0, r4
 *   0x082ac3b6  pop.w {r3, r4, r5, lr}
 *   0x082ac3ba  b.w #0x82ae63c
 *   0x082ae63c  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x082ae640  ldrh r4, [r0]
 *   0x082ae642  ldr r5, [pc, #0x174]
 *   0x082ae644  add r4, r0
 *   0x082ae646  sub sp, #0x24
 *   0x082ae648  ldrb r2, [r4, #9]
 *   0x082ae64a  and r1, r2, #0x3f
 *   0x082ae64e  cmp r2, #0xff
 *   0x082ae650  mov r6, r0
 *   0x082ae652  strb r1, [r5]
 *   0x082ae654  strb r1, [r5, #1]
 *   0x082ae656  bne #0x82ae67a
 *   0x082ae658  add r0, sp, #4
 *   0x082ae65a  bl #0x8299e80
 *   0x082ae65e  ldrb r3, [r4, #0xb]
 *   0x082ae660  lsls r3, r3, #0x1a
 *   0x082ae662  ite mi
 *   0x082ae664  ldrb.w r3, [sp, #6]
 *   0x082ae668  ldrb.w r3, [sp, #4]
 *   0x082ae66c  strb r3, [r4, #9]
 *   0x082ae66e  ldrh.w r3, [sp, #8]
 *   0x082ae672  strb r3, [r5]
 *   0x082ae674  ldrh.w r3, [sp, #0xa]
 *   0x082ae678  strb r3, [r5, #1]
 *   0x082ae67a  ldr r3, [pc, #0x140]
 *   0x082ae67c  ldrb r2, [r3]
 *   0x082ae67e  cmp r2, #1
 *   0x082ae680  beq #0x82ae6a8
 *   0x082ae682  movs r2, #1
 *   0x082ae684  strb r2, [r3]
 *   0x082ae686  ldr r3, [pc, #0x138]
 *   0x082ae688  add r0, sp, #4
 *   0x082ae68a  ldrb r3, [r3]
 *   0x082ae68c  strh.w r3, [sp, #4]
 *   0x082ae690  strh.w r3, [sp, #6]
 *   0x082ae694  strh.w r3, [sp, #8]
 *   0x082ae698  strh.w r3, [sp, #0xa]
 *   0x082ae69c  strh.w r3, [sp, #0x1a]
 *   0x082ae6a0  strh.w r3, [sp, #0x1c]
 *   0x082ae6a4  bl #0x829afd0
 *   0x082ae6a8  ldrb.w sb, [r4, #5]
 *   0x082ae6ac  cmp.w sb, #0xff
 *   0x082ae6b0  bne #0x82ae742
 *   0x082ae6b2  movs r1, #0x11
 *   0x082ae6b4  movw r0, #0xfc0d
 *   0x082ae6b8  bl #0x82abdb2
 *   0x082ae6bc  mov r5, r0
 *   0x082ae6be  cbnz r0, #0x82ae6ca
 *   0x082ae6c0  movs r4, #1
 *   0x082ae6c2  mov r0, r4
 *   0x082ae6c4  add sp, #0x24
 *   0x082ae6c6  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x082ae6ca  ldr.w r8, [pc, #0x118]
 *   0x082ae6ce  ldrh r7, [r0]
 *   0x082ae6d0  ldrb.w r4, [r8]
 *   0x082ae6d4  cmp r4, #1
 *   0x082ae6d6  add r7, r0
 *   0x082ae6d8  bne #0x82ae6f2
 *   0x082ae6da  movs r2, #0
 *   0x082ae6dc  movs r1, #4
 *   0x082ae6de  mov r0, sb
 *   0x082ae6e0  bl #0x829b564
 *   0x082ae6e4  cmp r0, #0
 *   0x082ae6e6  beq #0x82ae7a4
 *   0x082ae6e8  ldr r2, [pc, #0xd8]
 *   0x082ae6ea  movs r3, #0
 *   0x082ae6ec  strb.w r3, [r8]
 *   0x082ae6f0  strb r3, [r2]
 *   0x082ae6f2  bl #0x82ae3c4
 *   0x082ae6f6  ldr r3, [pc, #0xd0]
 *   0x082ae6f8  ldr r3, [r3]
 *   0x082ae6fa  str.w r3, [r7, #6]
 *   0x082ae6fe  ldr r3, [pc, #0xcc]
 *   0x082ae700  ldr r3, [r3]
 *   0x082ae702  str.w r3, [r7, #0xa]
 *   0x082ae706  ldr r3, [pc, #0xc8]
 *   0x082ae708  ldr r3, [r3]
 *   0x082ae70a  str.w r3, [r7, #0xe]
 *   0x082ae70e  ldr r3, [pc, #0xc4]
 *   0x082ae710  ldr r3, [r3]
 *   0x082ae712  str.w r3, [r7, #0x12]
 *   0x082ae716  ldr r3, [pc, #0xb0]
 *   0x082ae718  movs r4, #0
 *   0x082ae71a  str r4, [r3]
 *   0x082ae71c  ldr r3, [pc, #0xac]
 *   0x082ae71e  str r4, [r3]
 *   0x082ae720  ldr r3, [pc, #0xac]
 *   0x082ae722  str r4, [r3]
 *   0x082ae724  ldr r3, [pc, #0xac]
 *   0x082ae726  str r4, [r3]
 *   0x082ae728  ldr r3, [pc, #0xac]
 *   0x082ae72a  str r4, [r3]
 *   0x082ae72c  ldr r3, [pc, #0xac]
 *   0x082ae72e  str r4, [r3]
 *   0x082ae730  ldr r3, [pc, #0xac]
 *   0x082ae732  mov r0, r6
 *   0x082ae734  str r4, [r3]
 *   0x082ae736  bl #0x8309150
 *   0x082ae73a  mov r0, r5
 *   0x082ae73c  bl #0x82abc2c
 *   0x082ae740  b #0x82ae6c2
 *   0x082ae742  movs r1, #2
 *   0x082ae744  movw r0, #0xfc0d
 *   0x082ae748  bl #0x82abdb2
 *   0x082ae74c  mov r5, r0
 *   0x082ae74e  cmp r0, #0
 *   0x082ae750  beq #0x82ae6c0
 *   0x082ae752  ldrb r3, [r4, #5]
 *   0x082ae754  cmp r3, #0xb
 *   0x082ae756  bne #0x82ae76c
 *   0x082ae758  adds r0, r4, #3
 *   0x082ae75a  bl #0x82ae498
 *   0x082ae75e  movs r4, #1
 *   0x082ae760  cbz r0, #0x82ae7a4
 *   0x082ae762  ldr r3, [pc, #0x80]
 *   0x082ae764  strb r4, [r3]
 *   0x082ae766  ldr r3, [pc, #0x5c]
 *   0x082ae768  strb r4, [r3]
 *   0x082ae76a  b #0x82ae716
 *   0x082ae76c  cmp r3, #0xa
 *   0x082ae76e  bne #0x82ae792
 *   0x082ae770  movs r1, #1
 *   0x082ae772  movs r0, #5
 *   0x082ae774  bl #0x8309bb0
 *   0x082ae778  ldrb r2, [r4, #7]
 *   0x082ae77a  strb r2, [r0]
 *   0x082ae77c  movs r2, #0xfe
 *   0x082ae77e  strb r2, [r0, #1]
 *   0x082ae780  ldrb r2, [r4, #9]
 *   0x082ae782  strh.w r2, [r0, #3]
 *   0x082ae786  bl #0x829d764
 *   0x082ae78a  movs r4, #1
 *   0x082ae78c  cbz r0, #0x82ae7a4
 *   0x082ae78e  ldr r3, [pc, #0x54]
 *   0x082ae790  b #0x82ae768
 *   0x082ae792  subs r2, r3, #1
 *   0x082ae794  cmp r2, #3
 *   0x082ae796  bls #0x82ae79c
 *   0x082ae798  cmp r3, #9
 *   0x082ae79a  bne #0x82ae7ac
 *   0x082ae79c  adds r0, r4, #3
 *   0x082ae79e  bl #0x82ae4fc
 *   0x082ae7a2  b #0x82ae78a
 *   0x082ae7a4  mov r0, r5
 *   0x082ae7a6  bl #0x8309150
 *   0x082ae7aa  b #0x82ae6c2
 *   0x082ae7ac  ldrh r3, [r0]
 *   0x082ae7ae  add r3, r0
 *   0x082ae7b0  movs r2, #0xc
 *   0x082ae7b2  strb r2, [r3, #5]
 *   0x082ae7b4  b #0x82ae716
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08299e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829afd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ae3c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ae498(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ae4fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ac3b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082ac3b4;
L082ac3b4:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ae63c;
L082ae63c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = r6;
    *(uint32_t *)(_frame + 1024) = r7;
    *(uint32_t *)(_frame + 1028) = r8;
    *(uint32_t *)(_frame + 1032) = r9;
    *(uint32_t *)(_frame + 1036) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = 0x14208AE4u;
    r4 = r4 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r1 = (r2 & 0x0000003Fu);
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r1;
    if (!fZ) goto L082ae67a;
L082ae658:
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_08299e80(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 982));
    }
    if (!fN) {
        r3 = *(volatile uint8_t *)((_frame + 980));
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 984));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 986));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r3;
L082ae67a:
    r3 = 0x1420891Du;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ae6a8;
L082ae682:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = 0x1420891Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 986)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 1002)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    r0 = ext_0829afd0(r0, r1, r2, r3);
L082ae6a8:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r9) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x000000FFu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ae742;
L082ae6b2:
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFC0Du;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082ae6ca;
L082ae6c0:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae6c2:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    r6 = *(uint32_t *)(_frame + 1020);
    r7 = *(uint32_t *)(_frame + 1024);
    r8 = *(uint32_t *)(_frame + 1028);
    r9 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ae6ca:
    r8 = 0x142423EDu;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + r0;
    if (!fZ) goto L082ae6f2;
L082ae6da:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_0829b564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ae7a4;
L082ae6e8:
    r2 = 0x14245A74u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
L082ae6f2:
    r0 = ext_082ae3c4(r0, r1, r2, r3);
    r3 = 0x14245A8Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 6)) = (uint32_t)r3;
    r3 = 0x142423FCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint32_t)r3;
    r3 = 0x14245A7Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint32_t)r3;
    r3 = 0x142423F8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 18)) = (uint32_t)r3;
L082ae716:
    r3 = 0x14245A8Cu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 = 0x142423FCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 = 0x14245A7Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 = 0x142423F8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 = 0x14245A84u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 = 0x14245A80u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 = 0x14245A78u;
    r0 = r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082ae6c2;
L082ae742:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFC0Du;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ae6c0;
L082ae752:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ae76c;
L082ae758:
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082ae498(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r0 == 0) goto L082ae7a4;
L082ae762:
    r3 = 0x142423EDu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = 0x14245A74u;
L082ae768:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    goto L082ae716;
L082ae76c:
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ae792;
L082ae770:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
    r2 = 0x000000FEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint16_t)r2;
    r0 = ext_0829d764(r0, r1, r2, r3);
L082ae78a:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r0 == 0) goto L082ae7a4;
L082ae78e:
    r3 = 0x142423EDu;
    goto L082ae768;
L082ae792:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082ae79c;
L082ae798:
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ae7ac;
L082ae79c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082ae4fc(r0, r1, r2, r3);
    goto L082ae78a;
L082ae7a4:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082ae6c2;
L082ae7ac:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    goto L082ae716;
    return r0;
}
