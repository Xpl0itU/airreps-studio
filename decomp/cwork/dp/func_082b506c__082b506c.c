/*
 * func_082b506c — S865 CM4 image, flash 0x082B506C, 646 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082b506c  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x082b5070  ldr r6, [pc, #0x280]
 *   0x082b5072  ldr r5, [r6]
 *   0x082b5074  ldrb.w r8, [r5, #4]
 *   0x082b5078  mov r4, r0
 *   0x082b507a  mov.w sb, #6
 *   0x082b507e  mov r1, r4
 *   0x082b5080  mov r0, r8
 *   0x082b5082  bl #0x82d2d38
 *   0x082b5086  cbnz r0, #0x82b5090
 *   0x082b5088  movs r0, #1
 *   0x082b508a  add sp, #0xc
 *   0x082b508c  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x082b5090  ldrb r3, [r4]
 *   0x082b5092  cmp r3, #6
 *   0x082b5094  bhi.w #0x82b52e4
 *   0x082b5098  tbh [pc, r3, lsl #1]
 *   0x082b50aa  ldrb r7, [r5, #5]
 *   0x082b50ac  cmp r7, #1
 *   0x082b50ae  bne #0x82b50ca
 *   0x082b50b0  movs r0, #3
 *   0x082b50b2  bl #0x82cf654
 *   0x082b50b6  movw r2, #0x9c40
 *   0x082b50ba  strh r0, [r4, #8]
 *   0x082b50bc  movs r1, #4
 *   0x082b50be  add.w r0, r4, #0x10
 *   0x082b50c2  bl #0x82d2e0c
 *   0x082b50c6  strb r7, [r4]
 *   0x082b50c8  b #0x82b507e
 *   0x082b50ca  movs r0, #4
 *   0x082b50cc  bl #0x829b5d8
 *   0x082b50d0  movs r3, #3
 *   0x082b50d2  strh r0, [r4, #8]
 *   0x082b50d4  strb r3, [r4]
 *   0x082b50d6  b #0x82b507e
 *   0x082b50d8  mov r0, r4
 *   0x082b50da  bl #0x82d2e18
 *   0x082b50de  bl #0x82b4a04
 *   0x082b50e2  movs r0, #6
 *   0x082b50e4  bl #0x829b5d8
 *   0x082b50e8  strh r0, [r4, #8]
 *   0x082b50ea  add.w r0, r4, #0x10
 *   0x082b50ee  bl #0x82d198a
 *   0x082b50f2  movs r3, #5
 *   0x082b50f4  strb.w r3, [r5, #0xf2]
 *   0x082b50f8  movs r3, #2
 *   0x082b50fa  strb r3, [r4]
 *   0x082b50fc  b #0x82b5110
 *   0x082b50fe  ldr r0, [r6]
 *   0x082b5100  movs r2, #3
 *   0x082b5102  movs r1, #0x18
 *   0x082b5104  add.w r0, r0, #0x190
 *   0x082b5108  bl #0x82d287c
 *   0x082b510c  mov r7, r0
 *   0x082b510e  cbnz r0, #0x82b5114
 *   0x082b5110  movs r0, #0
 *   0x082b5112  b #0x82b508a
 *   0x082b5114  mov r1, r5
 *   0x082b5116  bl #0x82b4918
 *   0x082b511a  cmp r0, #0
 *   0x082b511c  beq #0x82b51ae
 *   0x082b511e  ldrh.w sb, [r7]
 *   0x082b5122  ldrh r2, [r7, #8]
 *   0x082b5124  add sb, r7
 *   0x082b5126  ldrh.w r3, [sb, #3]
 *   0x082b512a  subs r3, r3, r2
 *   0x082b512c  lsls r2, r3, #0x10
 *   0x082b512e  bmi #0x82b5142
 *   0x082b5130  rsbs r2, r3, #0
 *   0x082b5132  uxth r2, r2
 *   0x082b5134  uxth r3, r3
 *   0x082b5136  it pl
 *   0x082b5138  rsbs r3, r2, #0
 *   0x082b513a  movw r2, #0x7ffe
 *   0x082b513e  cmp r3, r2
 *   0x082b5140  ble #0x82b5182
 *   0x082b5142  movs r1, #0x28
 *   0x082b5144  mov r0, r7
 *   0x082b5146  bl #0x82afb5a
 *   0x082b514a  add.w r6, r5, #0x190
 *   0x082b514e  mov r4, r0
 *   0x082b5150  cbz r0, #0x82b5178
 *   0x082b5152  ldrh r2, [r7, #8]
 *   0x082b5154  ldrh.w r3, [sb, #3]
 *   0x082b5158  ldr r1, [pc, #0x19c]
 *   0x082b515a  str r2, [sp]
 *   0x082b515c  movs r0, #0
 *   0x082b515e  movs r2, #2
 *   0x082b5160  bl #0x81fd344
 *   0x082b5164  mov r2, r4
 *   0x082b5166  movs r1, #0x31
 *   0x082b5168  mov r0, r6
 *   0x082b516a  bl #0x82d0e28
 *   0x082b516e  movs r3, #6
 *   0x082b5170  strb.w r3, [r5, #0xf2]
 *   0x082b5174  movs r0, #2
 *   0x082b5176  b #0x82b508a
 *   0x082b5178  mov r1, r7
 *   0x082b517a  mov r0, r6
 *   0x082b517c  bl #0x83090a0
 *   0x082b5180  b #0x82b5088
 *   0x082b5182  mov r0, r4
 *   0x082b5184  bl #0x82d2e18
 *   0x082b5188  mov r2, r5
 *   0x082b518a  mov r1, r0
 *   0x082b518c  mov r0, r8
 *   0x082b518e  bl #0x829c710
 *   0x082b5192  ldr r2, [r6]
 *   0x082b5194  ldrb r3, [r2, #0xe]
 *   0x082b5196  orr r3, r3, #8
 *   0x082b519a  strb r3, [r2, #0xe]
 *   0x082b519c  mov r0, r7
 *   0x082b519e  bl #0x8309150
 *   0x082b51a2  add.w r0, r4, #0x18
 *   0x082b51a6  bl #0x82d1942
 *   0x082b51aa  movs r3, #6
 *   0x082b51ac  b #0x82b50fa
 *   0x082b51ae  ldr r3, [r6]
 *   0x082b51b0  ldrb r2, [r3, #0xe]
 *   0x082b51b2  bfi r2, r0, #3, #1
 *   0x082b51b6  mov r0, r4
 *   0x082b51b8  strb r2, [r3, #0xe]
 *   0x082b51ba  strb sb, [r0], #0x18
 *   0x082b51be  bl #0x82d1942
 *   0x082b51c2  mov r0, r7
 *   0x082b51c4  bl #0x8309150
 *   0x082b51c8  b #0x82b507e
 *   0x082b51ca  mov r0, r4
 *   0x082b51cc  bl #0x82d2e18
 *   0x082b51d0  mov r1, r8
 *   0x082b51d2  bl #0x829cd7a
 *   0x082b51d6  movs r3, #4
 *   0x082b51d8  b #0x82b50fa
 *   0x082b51da  ldr r0, [r6]
 *   0x082b51dc  movs r2, #7
 *   0x082b51de  movs r1, #0xe
 *   0x082b51e0  add.w r0, r0, #0x190
 *   0x082b51e4  bl #0x82d287c
 *   0x082b51e8  mov r7, r0
 *   0x082b51ea  cmp r0, #0
 *   0x082b51ec  beq #0x82b5110
 *   0x082b51ee  ldrh r1, [r0]
 *   0x082b51f0  ldr r3, [r6]
 *   0x082b51f2  ldr.w r2, [r5, #0x118]
 *   0x082b51f6  ldrh.w r3, [r3, #0x96]
 *   0x082b51fa  add r1, r0
 *   0x082b51fc  adds r3, #0xa
 *   0x082b51fe  ldrh r1, [r1, #2]
 *   0x082b5200  add r3, r1
 *   0x082b5202  strh r3, [r2, #0xc]
 *   0x082b5204  movs r0, #6
 *   0x082b5206  bl #0x829b5d8
 *   0x082b520a  movs r3, #5
 *   0x082b520c  strh r0, [r4, #8]
 *   0x082b520e  strb r3, [r4]
 *   0x082b5210  b #0x82b51c2
 *   0x082b5212  ldr r0, [r6]
 *   0x082b5214  ldr.w r3, [r0, #0x118]
 *   0x082b5218  ldrh r7, [r3, #4]
 *   0x082b521a  cbz r7, #0x82b524e
 *   0x082b521c  bl #0x82b4a4c
 *   0x082b5220  cmp r0, #0
 *   0x082b5222  beq.w #0x82b5088
 *   0x082b5226  movs r1, #2
 *   0x082b5228  bl #0x82d11a0
 *   0x082b522c  mov r0, r4
 *   0x082b522e  bl #0x82d2e18
 *   0x082b5232  mov r2, r5
 *   0x082b5234  mov r1, r0
 *   0x082b5236  mov r0, r8
 *   0x082b5238  bl #0x829c710
 *   0x082b523c  ldrb r3, [r5, #0xe]
 *   0x082b523e  orr r3, r3, #8
 *   0x082b5242  strb r3, [r5, #0xe]
 *   0x082b5244  movs r0, #0
 *   0x082b5246  movs r3, #6
 *   0x082b5248  str r0, [r4, #4]
 *   0x082b524a  strb r3, [r4]
 *   0x082b524c  b #0x82b508a
 *   0x082b524e  bl #0x82b4a4c
 *   0x082b5252  cmp r0, #0
 *   0x082b5254  beq.w #0x82b5088
 *   0x082b5258  movs r1, #2
 *   0x082b525a  bl #0x82d11a0
 *   0x082b525e  ldrb r3, [r5, #0xe]
 *   0x082b5260  bfi r3, r7, #3, #1
 *   0x082b5264  strb r3, [r5, #0xe]
 *   0x082b5266  strb.w sb, [r4]
 *   0x082b526a  b #0x82b507e
 *   0x082b526c  ldr r0, [r6]
 *   0x082b526e  movs r2, #7
 *   0x082b5270  movs r1, #0xf
 *   0x082b5272  add.w r0, r0, #0x190
 *   0x082b5276  bl #0x82d287c
 *   0x082b527a  cbnz r0, #0x82b5284
 *   0x082b527c  ldrb r3, [r5, #0xe]
 *   0x082b527e  lsls r7, r3, #0x1c
 *   0x082b5280  bmi.w #0x82b5110
 *   0x082b5284  ldr r1, [r6]
 *   0x082b5286  ldr.w r4, [r1, #0x118]
 *   0x082b528a  ldrb r3, [r4, #5]
 *   0x082b528c  cbnz r3, #0x82b52d0
 *   0x082b528e  ldrb.w r2, [r1, #0x112]
 *   0x082b5292  strb.w r2, [r1, #0x112]
 *   0x082b5296  ldrb r4, [r4, #4]
 *   0x082b5298  cbnz r4, #0x82b52da
 *   0x082b529a  ldrb.w r3, [r1, #0x111]
 *   0x082b529e  strb.w r3, [r1, #0x111]
 *   0x082b52a2  sub.w r4, r2, #0x80
 *   0x082b52a6  rsbs r2, r4, #0
 *   0x082b52a8  sub.w r6, r3, #0x80
 *   0x082b52ac  adcs r2, r4
 *   0x082b52ae  rsbs r3, r6, #0
 *   0x082b52b0  adcs r3, r6
 *   0x082b52b2  orr.w r3, r3, r2, lsl #1
 *   0x082b52b6  ldrb.w r2, [r1, #0x114]
 *   0x082b52ba  bic r2, r2, #3
 *   0x082b52be  orrs r3, r2
 *   0x082b52c0  strb.w r3, [r1, #0x114]
 *   0x082b52c4  cmp r0, #0
 *   0x082b52c6  beq.w #0x82b516e
 *   0x082b52ca  bl #0x8309150
 *   0x082b52ce  b #0x82b516e
 *   0x082b52d0  subs r3, #1
 *   0x082b52d2  movs r2, #1
 *   0x082b52d4  lsls r2, r3
 *   0x082b52d6  uxtb r2, r2
 *   0x082b52d8  b #0x82b5292
 *   0x082b52da  subs r4, #1
 *   0x082b52dc  movs r3, #1
 *   0x082b52de  lsls r3, r4
 *   0x082b52e0  uxtb r3, r3
 *   0x082b52e2  b #0x82b529e
 *   0x082b52e4  ldr r1, [pc, #0x14]
 *   0x082b52e6  ldr r0, [pc, #0x18]
 *   0x082b52e8  movw r2, #0x486
 *   0x082b52ec  bl #0x8267dd4
 *   0x082b52f0  b #0x82b5110
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829c710(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829cd7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afb5a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4918(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4a04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0e28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082b506c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b506c;
L082b506c:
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
    r6 = 0x14242404u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r4 = r0;
    r9 = 0x00000006u;
L082b507e:
    r1 = r4;
    r0 = r8;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 != 0) goto L082b5090;
L082b5088:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b508a:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b5090:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b52e4;
L082b5098:
    switch (r3) {
    case 0: goto L082b50aa;
    case 1: goto L082b50d8;
    case 2: goto L082b50fe;
    case 3: goto L082b51ca;
    case 4: goto L082b51da;
    case 5: goto L082b5212;
    case 6: goto L082b526c;
    default: return r0; }
L082b50aa:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b50ca;
L082b50b0:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r2 = 0x9C40u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000010u;
    r0 = ext_082d2e0c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    goto L082b507e;
L082b50ca:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b507e;
L082b50d8:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r0 = ext_082b4a04(r0, r1, r2, r3);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r0 = r4 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b50fa:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b5110;
L082b50fe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082b5114;
L082b5110:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b508a;
L082b5114:
    r1 = r5;
    r0 = ext_082b4918(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b51ae;
L082b511e:
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r9 = r9 + r7;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = sh_lsl(r3, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b5142;
L082b5130:
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    r3 = r3 & 0xFFFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r3 = 0x00000000u - r2;
    }
    r2 = 0x7FFEu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082b5182;
L082b5142:
    r1 = 0x00000028u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082afb5a(r0, r1, r2, r3);
    r6 = r5 + 0x00000190u;
    r4 = r0;
    if (r0 == 0) goto L082b5178;
L082b5152:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    r1 = 0x060C6A4Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x00000031u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d0e28(r0, r1, r2, r3);
L082b516e:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b508a;
L082b5178:
    r1 = r7;
    r0 = r6;
    r0 = ext_083090a0(r0, r1, r2, r3);
    goto L082b5088;
L082b5182:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r5;
    r1 = r0;
    r0 = r8;
    r0 = ext_0829c710(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    r3 = (r3 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint8_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4 + 0x00000018u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b50fa;
L082b51ae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    r2 = (r2 & ~0x00000008u) | ((r0 << 3) & 0x00000008u);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r9;
    r0 += 24;
    r0 = ext_082d1942(r0, r1, r2, r3);
L082b51c2:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b507e;
L082b51ca:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r8;
    r0 = ext_0829cd7a(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b50fa;
L082b51da:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5110;
L082b51ee:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 280));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 150));
    r1 = r1 + r0;
    { uint64_t _s = (uint64_t)(r3) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r3 = r3 + r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r3;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b51c2;
L082b5212:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 280));
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r7 == 0) goto L082b524e;
L082b521c:
    r0 = ext_082b4a4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5088;
L082b5226:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r5;
    r1 = r0;
    r0 = r8;
    r0 = ext_0829c710(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r3 = (r3 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b508a;
L082b524e:
    r0 = ext_082b4a4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5088;
L082b5258:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r3 = (r3 & ~0x00000008u) | ((r7 << 3) & 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r9;
    goto L082b507e;
L082b526c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    if (r0 != 0) goto L082b5284;
L082b527c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r7 = sh_lsl(r3, 0x0000001Cu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b5110;
L082b5284:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 280));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r3 != 0) goto L082b52d0;
L082b528e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 274));
L082b5292:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 274)) = (uint8_t)r2;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r4 != 0) goto L082b52da;
L082b529a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 273));
L082b529e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 273)) = (uint8_t)r3;
    r4 = r2 - 0x00000080u;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = r3 - 0x00000080u;
    { uint64_t _s = (uint64_t)(r2) + (r4) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r6) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 | sh_lsl(r2, 1u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 276));
    r2 = (r2 & ~0x00000003u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 276)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b516e;
L082b52ca:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b516e;
L082b52d0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r2, r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 & 0xFFu;
    goto L082b5292;
L082b52da:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 & 0xFFu;
    goto L082b529e;
L082b52e4:
    r1 = 0x0832FD53u;
    r0 = 0x0832E881u;
    r2 = 0x0486u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b5110;
    return r0;
}
