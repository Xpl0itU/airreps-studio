/*
 * func_082f50a0 — S865 CM4 image, flash 0x082F50A0, 762 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082f50a0  push.w {r4, r5, r6, r7, r8, sb}
 *   0x082f50a4  ldr r6, [r1]
 *   0x082f50a6  ldr r4, [r3, #4]
 *   0x082f50a8  subs r7, r4, r6
 *   0x082f50aa  cmp r7, r2
 *   0x082f50ac  bge #0x82f5160
 *   0x082f50ae  subs r2, r2, r7
 *   0x082f50b0  tst.w r7, #1
 *   0x082f50b4  beq #0x82f50be
 *   0x082f50b6  ldrb r5, [r6]
 *   0x082f50b8  strb r5, [r0]
 *   0x082f50ba  adds r6, #1
 *   0x082f50bc  adds r0, #1
 *   0x082f50be  asr.w ip, r7, #1
 *   0x082f50c2  subs.w r8, ip, #1
 *   0x082f50c6  bmi #0x82f515e
 *   0x082f50c8  mov sb, r0
 *   0x082f50ca  and r7, r8, #7
 *   0x082f50ce  ldrb r4, [r6], #2
 *   0x082f50d2  strb r4, [sb], #2
 *   0x082f50d6  ldrb r5, [r6, #-0x1]
 *   0x082f50da  strb r5, [sb, #-0x1]
 *   0x082f50de  add.w r5, sb, #2
 *   0x082f50e2  adds r4, r6, #2
 *   0x082f50e4  add.w r6, r8, #-1
 *   0x082f50e8  cmp.w r8, #0
 *   0x082f50ec  bne.w #0x82f52d8
 *   0x082f50f0  b #0x82f515a
 *   0x082f50f2  ldrb r7, [r4, #-0x2]
 *   0x082f50f6  strb r7, [r5, #-0x2]
 *   0x082f50fa  ldrb r8, [r4, #-0x1]
 *   0x082f50fe  strb r8, [r5, #-0x1]
 *   0x082f5102  ldrb sb, [r4], #2
 *   0x082f5106  strb sb, [r5], #2
 *   0x082f510a  ldrb r7, [r4, #-0x1]
 *   0x082f510e  strb r7, [r5, #-0x1]
 *   0x082f5112  mov r7, r5
 *   0x082f5114  mov r8, r4
 *   0x082f5116  ldrb sb, [r8], #2
 *   0x082f511a  strb sb, [r7], #2
 *   0x082f511e  ldrb r8, [r8, #-0x1]
 *   0x082f5122  strb r8, [r7, #-0x1]
 *   0x082f5126  ldrb r7, [r4, #2]
 *   0x082f5128  strb r7, [r5, #2]
 *   0x082f512a  ldrb r7, [r4, #3]
 *   0x082f512c  strb r7, [r5, #3]
 *   0x082f512e  ldrb r7, [r4, #4]
 *   0x082f5130  strb r7, [r5, #4]
 *   0x082f5132  ldrb r7, [r4, #5]
 *   0x082f5134  strb r7, [r5, #5]
 *   0x082f5136  ldrb r7, [r4, #6]
 *   0x082f5138  strb r7, [r5, #6]
 *   0x082f513a  ldrb r7, [r4, #7]
 *   0x082f513c  strb r7, [r5, #7]
 *   0x082f513e  ldrb r7, [r4, #8]
 *   0x082f5140  strb r7, [r5, #8]
 *   0x082f5142  ldrb r7, [r4, #9]
 *   0x082f5144  strb r7, [r5, #9]
 *   0x082f5146  ldrb r7, [r4, #0xa]
 *   0x082f5148  strb r7, [r5, #0xa]
 *   0x082f514a  ldrb r7, [r4, #0xb]
 *   0x082f514c  strb r7, [r5, #0xb]
 *   0x082f514e  subs r6, #8
 *   0x082f5150  adds r5, #0xe
 *   0x082f5152  adds r4, #0xe
 *   0x082f5154  cmp.w r6, #-1
 *   0x082f5158  bne #0x82f50f2
 *   0x082f515a  add.w r0, r0, ip, lsl #1
 *   0x082f515e  ldr r6, [r3]
 *   0x082f5160  tst.w r2, #1
 *   0x082f5164  beq #0x82f516e
 *   0x082f5166  ldrb r5, [r6]
 *   0x082f5168  strb r5, [r0]
 *   0x082f516a  adds r6, #1
 *   0x082f516c  adds r0, #1
 *   0x082f516e  asrs r2, r2, #1
 *   0x082f5170  subs.w ip, r2, #1
 *   0x082f5174  bmi #0x82f5208
 *   0x082f5176  mov r4, r6
 *   0x082f5178  and r7, ip, #7
 *   0x082f517c  ldrb sb, [r4], #2
 *   0x082f5180  strb sb, [r0], #2
 *   0x082f5184  ldrb r8, [r4, #-0x1]
 *   0x082f5188  strb r8, [r0, #-0x1]
 *   0x082f518c  adds r0, #2
 *   0x082f518e  adds r4, #2
 *   0x082f5190  add.w r5, ip, #-1
 *   0x082f5194  cmp.w ip, #0
 *   0x082f5198  bne #0x82f5218
 *   0x082f519a  b #0x82f5204
 *   0x082f519c  ldrb sb, [r4, #-0x2]
 *   0x082f51a0  strb sb, [r0, #-0x2]
 *   0x082f51a4  ldrb r8, [r4, #-0x1]
 *   0x082f51a8  strb r8, [r0, #-0x1]
 *   0x082f51ac  ldrb ip, [r4], #2
 *   0x082f51b0  strb ip, [r0], #2
 *   0x082f51b4  ldrb r7, [r4, #-0x1]
 *   0x082f51b8  strb r7, [r0, #-0x1]
 *   0x082f51bc  mov sb, r0
 *   0x082f51be  mov ip, r4
 *   0x082f51c0  ldrb r7, [ip], #2
 *   0x082f51c4  strb r7, [sb], #2
 *   0x082f51c8  ldrb r7, [ip, #-0x1]
 *   0x082f51cc  strb r7, [sb, #-0x1]
 *   0x082f51d0  ldrb r7, [r4, #2]
 *   0x082f51d2  strb r7, [r0, #2]
 *   0x082f51d4  ldrb r7, [r4, #3]
 *   0x082f51d6  strb r7, [r0, #3]
 *   0x082f51d8  ldrb r7, [r4, #4]
 *   0x082f51da  strb r7, [r0, #4]
 *   0x082f51dc  ldrb r7, [r4, #5]
 *   0x082f51de  strb r7, [r0, #5]
 *   0x082f51e0  ldrb r7, [r4, #6]
 *   0x082f51e2  strb r7, [r0, #6]
 *   0x082f51e4  ldrb r7, [r4, #7]
 *   0x082f51e6  strb r7, [r0, #7]
 *   0x082f51e8  ldrb r7, [r4, #8]
 *   0x082f51ea  strb r7, [r0, #8]
 *   0x082f51ec  ldrb r7, [r4, #9]
 *   0x082f51ee  strb r7, [r0, #9]
 *   0x082f51f0  ldrb r7, [r4, #0xa]
 *   0x082f51f2  strb r7, [r0, #0xa]
 *   0x082f51f4  ldrb r7, [r4, #0xb]
 *   0x082f51f6  strb r7, [r0, #0xb]
 *   0x082f51f8  subs r5, #8
 *   0x082f51fa  adds r0, #0xe
 *   0x082f51fc  adds r4, #0xe
 *   0x082f51fe  cmp.w r5, #-1
 *   0x082f5202  bne #0x82f519c
 *   0x082f5204  add.w r6, r6, r2, lsl #1
 *   0x082f5208  ldr r5, [r3, #4]
 *   0x082f520a  cmp r5, r6
 *   0x082f520c  it eq
 *   0x082f520e  ldr r6, [r3]
 *   0x082f5210  str r6, [r1]
 *   0x082f5212  pop.w {r4, r5, r6, r7, r8, sb}
 *   0x082f5216  bx lr
 *   0x082f5218  cmp r7, #0
 *   0x082f521a  beq #0x82f519c
 *   0x082f521c  cmp r7, #1
 *   0x082f521e  beq #0x82f52b8
 *   0x082f5220  cmp r7, #2
 *   0x082f5222  beq #0x82f52a2
 *   0x082f5224  cmp r7, #3
 *   0x082f5226  beq #0x82f528c
 *   0x082f5228  cmp r7, #4
 *   0x082f522a  beq #0x82f5276
 *   0x082f522c  cmp r7, #5
 *   0x082f522e  beq #0x82f5260
 *   0x082f5230  cmp r7, #6
 *   0x082f5232  beq #0x82f524a
 *   0x082f5234  ldrb ip, [r4, #-0x2]
 *   0x082f5238  strb ip, [r0, #-0x2]
 *   0x082f523c  ldrb r7, [r4, #-0x1]
 *   0x082f5240  strb r7, [r0, #-0x1]
 *   0x082f5244  subs r5, #1
 *   0x082f5246  adds r0, #2
 *   0x082f5248  adds r4, #2
 *   0x082f524a  ldrb sb, [r4, #-0x2]
 *   0x082f524e  strb sb, [r0, #-0x2]
 *   0x082f5252  ldrb r8, [r4, #-0x1]
 *   0x082f5256  strb r8, [r0, #-0x1]
 *   0x082f525a  subs r5, #1
 *   0x082f525c  adds r0, #2
 *   0x082f525e  adds r4, #2
 *   0x082f5260  ldrb ip, [r4, #-0x2]
 *   0x082f5264  strb ip, [r0, #-0x2]
 *   0x082f5268  ldrb r7, [r4, #-0x1]
 *   0x082f526c  strb r7, [r0, #-0x1]
 *   0x082f5270  subs r5, #1
 *   0x082f5272  adds r0, #2
 *   0x082f5274  adds r4, #2
 *   0x082f5276  ldrb sb, [r4, #-0x2]
 *   0x082f527a  strb sb, [r0, #-0x2]
 *   0x082f527e  ldrb r8, [r4, #-0x1]
 *   0x082f5282  strb r8, [r0, #-0x1]
 *   0x082f5286  subs r5, #1
 *   0x082f5288  adds r0, #2
 *   0x082f528a  adds r4, #2
 *   0x082f528c  ldrb ip, [r4, #-0x2]
 *   0x082f5290  strb ip, [r0, #-0x2]
 *   0x082f5294  ldrb r7, [r4, #-0x1]
 *   0x082f5298  strb r7, [r0, #-0x1]
 *   0x082f529c  subs r5, #1
 *   0x082f529e  adds r0, #2
 *   0x082f52a0  adds r4, #2
 *   0x082f52a2  ldrb sb, [r4, #-0x2]
 *   0x082f52a6  strb sb, [r0, #-0x2]
 *   0x082f52aa  ldrb r8, [r4, #-0x1]
 *   0x082f52ae  strb r8, [r0, #-0x1]
 *   0x082f52b2  subs r5, #1
 *   0x082f52b4  adds r0, #2
 *   0x082f52b6  adds r4, #2
 *   0x082f52b8  ldrb ip, [r4, #-0x2]
 *   0x082f52bc  strb ip, [r0, #-0x2]
 *   0x082f52c0  ldrb r7, [r4, #-0x1]
 *   0x082f52c4  strb r7, [r0, #-0x1]
 *   0x082f52c8  subs r5, #1
 *   0x082f52ca  adds r0, #2
 *   0x082f52cc  adds r4, #2
 *   0x082f52ce  cmp.w r5, #-1
 *   0x082f52d2  bne.w #0x82f519c
 *   0x082f52d6  b #0x82f5204
 *   0x082f52d8  cmp r7, #0
 *   0x082f52da  beq.w #0x82f50f2
 *   0x082f52de  cmp r7, #1
 *   0x082f52e0  beq #0x82f537a
 *   0x082f52e2  cmp r7, #2
 *   0x082f52e4  beq #0x82f5364
 *   0x082f52e6  cmp r7, #3
 *   0x082f52e8  beq #0x82f534e
 *   0x082f52ea  cmp r7, #4
 *   0x082f52ec  beq #0x82f5338
 *   0x082f52ee  cmp r7, #5
 *   0x082f52f0  beq #0x82f5322
 *   0x082f52f2  cmp r7, #6
 *   0x082f52f4  beq #0x82f530c
 *   0x082f52f6  ldrb r8, [r4, #-0x2]
 *   0x082f52fa  strb r8, [r5, #-0x2]
 *   0x082f52fe  ldrb sb, [r4, #-0x1]
 *   0x082f5302  strb sb, [r5, #-0x1]
 *   0x082f5306  subs r6, #1
 *   0x082f5308  adds r5, #2
 *   0x082f530a  adds r4, #2
 *   0x082f530c  ldrb r7, [r4, #-0x2]
 *   0x082f5310  strb r7, [r5, #-0x2]
 *   0x082f5314  ldrb r8, [r4, #-0x1]
 *   0x082f5318  strb r8, [r5, #-0x1]
 *   0x082f531c  subs r6, #1
 *   0x082f531e  adds r5, #2
 *   0x082f5320  adds r4, #2
 *   0x082f5322  ldrb sb, [r4, #-0x2]
 *   0x082f5326  strb sb, [r5, #-0x2]
 *   0x082f532a  ldrb r7, [r4, #-0x1]
 *   0x082f532e  strb r7, [r5, #-0x1]
 *   0x082f5332  subs r6, #1
 *   0x082f5334  adds r5, #2
 *   0x082f5336  adds r4, #2
 *   0x082f5338  ldrb r8, [r4, #-0x2]
 *   0x082f533c  strb r8, [r5, #-0x2]
 *   0x082f5340  ldrb sb, [r4, #-0x1]
 *   0x082f5344  strb sb, [r5, #-0x1]
 *   0x082f5348  subs r6, #1
 *   0x082f534a  adds r5, #2
 *   0x082f534c  adds r4, #2
 *   0x082f534e  ldrb r7, [r4, #-0x2]
 *   0x082f5352  strb r7, [r5, #-0x2]
 *   0x082f5356  ldrb r8, [r4, #-0x1]
 *   0x082f535a  strb r8, [r5, #-0x1]
 *   0x082f535e  subs r6, #1
 *   0x082f5360  adds r5, #2
 *   0x082f5362  adds r4, #2
 *   0x082f5364  ldrb sb, [r4, #-0x2]
 *   0x082f5368  strb sb, [r5, #-0x2]
 *   0x082f536c  ldrb r7, [r4, #-0x1]
 *   0x082f5370  strb r7, [r5, #-0x1]
 *   0x082f5374  subs r6, #1
 *   0x082f5376  adds r5, #2
 *   0x082f5378  adds r4, #2
 *   0x082f537a  ldrb r8, [r4, #-0x2]
 *   0x082f537e  strb r8, [r5, #-0x2]
 *   0x082f5382  ldrb sb, [r4, #-0x1]
 *   0x082f5386  strb sb, [r5, #-0x1]
 *   0x082f538a  subs r6, #1
 *   0x082f538c  adds r5, #2
 *   0x082f538e  adds r4, #2
 *   0x082f5390  cmp.w r6, #-1
 *   0x082f5394  bne.w #0x82f50f2
 *   0x082f5398  b #0x82f515a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t func_082f50a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f50a0;
L082f50a0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = r9;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f5160;
L082f50ae:
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    _res = (r7 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f50be;
L082f50b6:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082f50be:
    r12 = (uint32_t)((int32_t)r7 >> (0x00000001u & 0xFFu));
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    if (fN) goto L082f515e;
L082f50c8:
    r9 = r0;
    r7 = (r8 & 0x00000007u);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r4;
    r9 += 2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1)) = (uint8_t)r5;
    r5 = r9 + 0x00000002u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r6 = r8 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f52d8;
L082f50f0:
    goto L082f515a;
L082f50f2:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r7;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r9;
    r5 += 2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r7;
    r7 = r5;
    r8 = r4;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r8 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r9;
    r7 += 2;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -1)) = (uint8_t)r8;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r6) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0xFFFFFFFFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f50f2;
L082f515a:
    r0 = r0 + sh_lsl(r12, 1u);
L082f515e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L082f5160:
    _res = (r2 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f516e;
L082f5166:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082f516e:
    r2 = sh_asr(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    if (fN) goto L082f5208;
L082f5176:
    r4 = r6;
    r7 = (r12 & 0x00000007u);
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r9;
    r0 += 2;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = r12 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5218;
L082f519a:
    goto L082f5204;
L082f519c:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r12;
    r0 += 2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    r9 = r0;
    r12 = r4;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12));
    r12 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r7;
    r9 += 2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r5) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0xFFFFFFFFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f519c;
L082f5204:
    r6 = r6 + sh_lsl(r2, 1u);
L082f5208:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r6;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    r9 = *(uint32_t *)(_frame + 1020);
    return r0;
L082f5218:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f519c;
L082f521c:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f52b8;
L082f5220:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f52a2;
L082f5224:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f528c;
L082f5228:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5276;
L082f522c:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5260;
L082f5230:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f524a;
L082f5234:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f524a:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5260:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5276:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f528c:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f52a2:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f52b8:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r5) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0xFFFFFFFFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f519c;
L082f52d6:
    goto L082f5204;
L082f52d8:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f50f2;
L082f52de:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f537a;
L082f52e2:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5364;
L082f52e6:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f534e;
L082f52ea:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5338;
L082f52ee:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5322;
L082f52f2:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f530c;
L082f52f6:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f530c:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r7;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5322:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r9;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5338:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f534e:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r7;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5364:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r9;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f537a:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r6) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0xFFFFFFFFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f50f2;
L082f5398:
    goto L082f515a;
    return r0;
}
