/*
 * boot_0800b1ac — boot region, flash 0x0800B1AC, entry of shared-body
 * unit span [0x0800B1AC, 0x0800B358).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800b1ac  push.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0800b1b0  ldr r2, [r0]
 *   0x0800b1b2  mov sl, r1
 *   0x0800b1b4  ldr r1, [r0, #0x14]
 *   0x0800b1b6  mvns r2, r2
 *   0x0800b1b8  cmp r1, r2
 *   0x0800b1ba  mov fp, r0
 *   0x0800b1bc  beq #0x800b1c0
 *   0x0800b1be  b #0x800b1be
 *   0x0800b1c0  ldr r4, [pc, #0x188]
 *   0x0800b1c2  bic r8, sl, #0xf0000000
 *   0x0800b1c6  movs r5, #1
 *   0x0800b1c8  mov r7, r4
 *   0x0800b1ca  mov r1, r8
 *   0x0800b1cc  mov r0, fp
 *   0x0800b1ce  str.w r5, [r4, #0x68c]
 *   0x0800b1d2  bl #0x800aff8
 *   0x0800b1d6  cmn.w r0, #0x79
 *   0x0800b1da  mov sb, r0
 *   0x0800b1dc  beq #0x800b1ca
 *   0x0800b1de  ldr.w r4, [r4, #0x1b0]
 *   0x0800b1e2  ldr.w r0, [fp, #0x18]
 *   0x0800b1e6  mov r1, r4
 *   0x0800b1e8  bl #0x8003fc4
 *   0x0800b1ec  mov r1, r8
 *   0x0800b1ee  mov r0, fp
 *   0x0800b1f0  bl #0x800a4fa
 *   0x0800b1f4  mov r1, r4
 *   0x0800b1f6  str.w r0, [fp, #0x18]
 *   0x0800b1fa  mov r5, r0
 *   0x0800b1fc  bl #0x8003fc4
 *   0x0800b200  ldrh.w r2, [fp, #0xba]
 *   0x0800b204  ands.w r1, r2, r0, lsr #10
 *   0x0800b208  mov r4, r0
 *   0x0800b20a  lsr.w ip, r0, #0xa
 *   0x0800b20e  mov.w r6, #1
 *   0x0800b212  beq #0x800b25e
 *   0x0800b214  lsr.w r1, sl, #0x1c
 *   0x0800b218  subs r2, r1, #1
 *   0x0800b21a  cmp r2, #1
 *   0x0800b21c  bls #0x800b262
 *   0x0800b21e  cmp r1, #4
 *   0x0800b220  beq #0x800b2a0
 *   0x0800b222  cmp.w r4, #0x8000
 *   0x0800b226  beq #0x800b298
 *   0x0800b228  cmp.w r4, #0x10000
 *   0x0800b22c  beq #0x800b2a0
 *   0x0800b22e  cmp.w r4, #0x1000
 *   0x0800b232  bne.w #0x800b344
 *   0x0800b236  ldr.w r2, [fp, #0xb0]
 *   0x0800b23a  ldrb r1, [r2, #6]
 *   0x0800b23c  strb r1, [r2, #5]
 *   0x0800b23e  b #0x800b26e
 *   0x0800b240  lsls r3, r2, #0x1f
 *   0x0800b242  ittt mi
 *   0x0800b244  add.w r4, r1, #0xa
 *   0x0800b248  mov r6, ip
 *   0x0800b24a  lsl.w r4, lr, r4
 *   0x0800b24e  lsrs r2, r2, #1
 *   0x0800b250  lsr.w ip, ip, #1
 *   0x0800b254  adds r1, #1
 *   0x0800b256  tst.w ip, #1
 *   0x0800b25a  beq #0x800b240
 *   0x0800b25c  b #0x800b214
 *   0x0800b25e  mov lr, r6
 *   0x0800b260  b #0x800b256
 *   0x0800b262  cmp r1, #2
 *   0x0800b264  beq #0x800b298
 *   0x0800b266  cmp r1, #4
 *   0x0800b268  beq #0x800b2a0
 *   0x0800b26a  cmp r1, #1
 *   0x0800b26c  beq #0x800b236
 *   0x0800b26e  cmp r6, #0
 *   0x0800b270  beq #0x800b33a
 *   0x0800b272  mov.w sl, #2
 *   0x0800b276  mov r1, r8
 *   0x0800b278  mov r0, fp
 *   0x0800b27a  str.w sl, [r7, #0x68c]
 *   0x0800b27e  bl #0x800aff8
 *   0x0800b282  adds r0, #0x79
 *   0x0800b284  beq #0x800b276
 *   0x0800b286  bl #0x800a348
 *   0x0800b28a  ldrb.w r2, [r7, #0x684]
 *   0x0800b28e  mov sb, r0
 *   0x0800b290  cbz r2, #0x800b2a8
 *   0x0800b292  bl #0x800b7b8
 *   0x0800b296  b #0x800b276
 *   0x0800b298  ldr.w r2, [fp, #0xb0]
 *   0x0800b29c  ldrb r1, [r2, #7]
 *   0x0800b29e  b #0x800b23c
 *   0x0800b2a0  ldr.w r2, [fp, #0xb0]
 *   0x0800b2a4  ldrb r1, [r2, #8]
 *   0x0800b2a6  b #0x800b23c
 *   0x0800b2a8  strb.w sl, [fp, #0xc4]
 *   0x0800b2ac  mov r0, fp
 *   0x0800b2ae  bl #0x800a400
 *   0x0800b2b2  movs r2, #1
 *   0x0800b2b4  strb.w r2, [r7, #0x685]
 *   0x0800b2b8  ldr.w r2, [fp, #0xb0]
 *   0x0800b2bc  ldrb.w r1, [fp, #0xc5]
 *   0x0800b2c0  ldrb r2, [r2, #5]
 *   0x0800b2c2  ldrh.w sl, [fp, #0xc6]
 *   0x0800b2c6  mov r0, r5
 *   0x0800b2c8  bl #0x800a4ac
 *   0x0800b2cc  cmp r1, #3
 *   0x0800b2ce  it eq
 *   0x0800b2d0  bic ip, r0, #0xff
 *   0x0800b2d4  ldr r3, [pc, #0x78]
 *   0x0800b2d6  itet ne
 *   0x0800b2d8  orr.w r2, r2, r0, lsl #8
 *   0x0800b2dc  orr.w r2, ip, r2
 *   0x0800b2e0  lsrs r0, r0, #0x18
 *   0x0800b2e2  str r2, [r3]
 *   0x0800b2e4  str r0, [r3, #4]
 *   0x0800b2e6  sub.w r3, r3, #0x800
 *   0x0800b2ea  adds r1, #1
 *   0x0800b2ec  movs r2, #0
 *   0x0800b2ee  str r1, [r3, #0x10]
 *   0x0800b2f0  mov r0, sl
 *   0x0800b2f2  str r2, [r3, #0x14]
 *   0x0800b2f4  bl #0x800b634
 *   0x0800b2f8  bl #0x800b5e8
 *   0x0800b2fc  movs r2, #0
 *   0x0800b2fe  ldr r1, [pc, #0x54]
 *   0x0800b300  str.w r2, [r7, #0x690]
 *   0x0800b304  movs r0, #1
 *   0x0800b306  bl #0x800c0e0
 *   0x0800b30a  movs r2, #3
 *   0x0800b30c  mov r0, sb
 *   0x0800b30e  str.w r2, [r7, #0x68c]
 *   0x0800b312  bl #0x800b7b8
 *   0x0800b316  mov r1, r8
 *   0x0800b318  mov r0, fp
 *   0x0800b31a  bl #0x800aff8
 *   0x0800b31e  cmn.w r0, #0x79
 *   0x0800b322  mov sb, r0
 *   0x0800b324  bne #0x800b32e
 *   0x0800b326  movs r0, #0xdf
 *   0x0800b328  bl #0x800b8d4
 *   0x0800b32c  b #0x800b316
 *   0x0800b32e  movs r2, #4
 *   0x0800b330  str.w r2, [r7, #0x68c]
 *   0x0800b334  subs r6, #1
 *   0x0800b336  add r5, r4
 *   0x0800b338  b #0x800b26e
 *   0x0800b33a  strb.w r6, [fp, #0xc4]
 *   0x0800b33e  mov r0, sb
 *   0x0800b340  pop.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0800b344  mov.w sb, #-1
 *   0x0800b348  b #0x800b33e
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a400(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a4ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a4fa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800aff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800b1ac"), used))
uint32_t boot_0800b1ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b1ac;
L0800b1ac:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r10 = r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = ~r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r0;
    if (fZ) goto L0800b1c0;
L0800b1be:
    goto L0800b1be;
L0800b1c0:
    r4 = 0x04015000u;
    r8 = (r10 & ~0xF0000000u);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r4;
L0800b1ca:
    r1 = r8;
    r0 = r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1676)) = (uint32_t)r5;
    r0 = ext_0800aff8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000079u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000079u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    if (fZ) goto L0800b1ca;
L0800b1de:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24));
    r1 = r4;
    r0 = ext_08003fc4(r0, r1, r2, r3);
    r1 = r8;
    r0 = r11;
    r0 = ext_0800a4fa(r0, r1, r2, r3);
    r1 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = (uint32_t)r0;
    r5 = r0;
    r0 = ext_08003fc4(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 186));
    r1 = (r2 & sh_lsr(r0, 10u));
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    r12 = r0 >> (0x0000000Au & 0xFFu);
    r6 = 0x00000001u;
    if (fZ) goto L0800b25e;
L0800b214:
    r1 = r10 >> (0x0000001Cu & 0xFFu);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800b262;
L0800b21e:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b2a0;
L0800b222:
    { int64_t _d = (int64_t)(r4) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00008000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b298;
L0800b228:
    { int64_t _d = (int64_t)(r4) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00010000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b2a0;
L0800b22e:
    { int64_t _d = (int64_t)(r4) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00001000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b344;
L0800b236:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 176));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
L0800b23c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r1;
    goto L0800b26e;
L0800b240:
    r3 = sh_lsl(r2, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r4 = r1 + 0x0000000Au;
    }
    if (fN) {
        r6 = r12;
    }
    if (fN) {
        r4 = lr_ << (r4 & 0xFFu);
    }
    r2 = sh_lsr(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r12 >> (0x00000001u & 0xFFu);
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L0800b256:
    _res = (r12 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b240;
L0800b25c:
    goto L0800b214;
L0800b25e:
    lr_ = r6;
    goto L0800b256;
L0800b262:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b298;
L0800b266:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b2a0;
L0800b26a:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b236;
L0800b26e:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b33a;
L0800b272:
    r10 = 0x00000002u;
L0800b276:
    r1 = r8;
    r0 = r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1676)) = (uint32_t)r10;
    r0 = ext_0800aff8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000079u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000079u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0800b276;
L0800b286:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1668));
    r9 = r0;
    if (r2 == 0) goto L0800b2a8;
L0800b292:
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    goto L0800b276;
L0800b298:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 176));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    goto L0800b23c;
L0800b2a0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 176));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    goto L0800b23c;
L0800b2a8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 196)) = (uint8_t)r10;
    r0 = r11;
    r0 = ext_0800a400(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1669)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 176));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 197));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 198));
    r0 = r5;
    r0 = ext_0800a4ac(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = (r0 & ~0x000000FFu);
    }
    r3 = 0xA0070800u;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = (r2 | sh_lsl(r0, 8u));
    }
    if (fZ) {
        r2 = (r12 | r2);
    }
    if (!fZ) {
        r0 = r0 >> (0x00000018u & 0xFFu);
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r0;
    r3 = r3 - 0x00000800u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r1;
    r0 = r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r0 = ext_0800b634(r0, r1, r2, r3);
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04015694u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1680)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1676)) = (uint32_t)r2;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800b316:
    r1 = r8;
    r0 = r11;
    r0 = ext_0800aff8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000079u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000079u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    if (!fZ) goto L0800b32e;
L0800b326:
    r0 = 0x000000DFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    goto L0800b316;
L0800b32e:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1676)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r5 = r5 + r4;
    goto L0800b26e;
L0800b33a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 196)) = (uint8_t)r6;
L0800b33e:
    r0 = r9;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b344:
    r9 = 0xFFFFFFFFu;
    goto L0800b33e;
    return r0;
}
