/*
 * func_0822b20c — S865 CM4 image, flash 0x0822B20C, 574 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0822b20c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0822b210  mov r4, r0
 *   0x0822b212  sub sp, #0x2c
 *   0x0822b214  cmp r0, #0
 *   0x0822b216  beq.w #0x822b444
 *   0x0822b21a  str r0, [sp, #0xc]
 *   0x0822b21c  bl #0x81cb184
 *   0x0822b220  ldr r2, [pc, #0x228]
 *   0x0822b222  str r0, [sp, #0x10]
 *   0x0822b224  uxth r1, r0
 *   0x0822b226  mov r0, r4
 *   0x0822b228  bl #0x822ae5c
 *   0x0822b22c  ldr r3, [pc, #0x220]
 *   0x0822b22e  str r3, [sp]
 *   0x0822b230  movw r2, #0x2b2
 *   0x0822b234  movs r3, #1
 *   0x0822b236  ldr r1, [pc, #0x21c]
 *   0x0822b238  ldr r0, [pc, #0x21c]
 *   0x0822b23a  str r4, [sp, #4]
 *   0x0822b23c  bl #0x8308db0
 *   0x0822b240  ldr r2, [sp, #0xc]
 *   0x0822b242  ldrb r3, [r2]
 *   0x0822b244  and r3, r3, #0xdf
 *   0x0822b248  cmp r3, #0x41
 *   0x0822b24a  ldrb r3, [r2, #2]
 *   0x0822b24c  bne #0x822b25c
 *   0x0822b24e  ldrb r2, [r2, #1]
 *   0x0822b250  and r2, r2, #0xdf
 *   0x0822b254  cmp r2, #0x54
 *   0x0822b256  bne #0x822b25c
 *   0x0822b258  cmp r3, #0xd
 *   0x0822b25a  beq #0x822b262
 *   0x0822b25c  cmp r3, #0xa
 *   0x0822b25e  beq #0x822b262
 *   0x0822b260  cbnz r3, #0x822b27a
 *   0x0822b262  ldr r0, [pc, #0x1f8]
 *   0x0822b264  bl #0x81cb184
 *   0x0822b268  mov r1, r0
 *   0x0822b26a  ldr r0, [pc, #0x1f0]
 *   0x0822b26c  bl #0x822baa8
 *   0x0822b270  movs r4, #0
 *   0x0822b272  mov r0, r4
 *   0x0822b274  add sp, #0x2c
 *   0x0822b276  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0822b27a  ldr r1, [pc, #0x1e4]
 *   0x0822b27c  ldr r0, [pc, #0x1d8]
 *   0x0822b27e  movs r2, #0
 *   0x0822b280  bl #0x8309260
 *   0x0822b284  movs r3, #0
 *   0x0822b286  ldrd r0, r1, [sp, #0xc]
 *   0x0822b28a  cmp r1, r3
 *   0x0822b28c  bhi #0x822b2a4
 *   0x0822b28e  cmp r1, #3
 *   0x0822b290  bls #0x822b29e
 *   0x0822b292  movs r4, #0
 *   0x0822b294  subs r6, r1, #1
 *   0x0822b296  uxth r3, r4
 *   0x0822b298  cmp r3, r6
 *   0x0822b29a  mov r2, r3
 *   0x0822b29c  blo #0x822b2be
 *   0x0822b29e  mov.w r4, #-1
 *   0x0822b2a2  b #0x822b332
 *   0x0822b2a4  ldrb r2, [r0, r3]
 *   0x0822b2a6  cmp r2, #0x3d
 *   0x0822b2a8  add.w r4, r0, r3
 *   0x0822b2ac  beq #0x822b28e
 *   0x0822b2ae  sub.w r1, r2, #0x61
 *   0x0822b2b2  cmp r1, #0x19
 *   0x0822b2b4  itt ls
 *   0x0822b2b6  subs r2, #0x20
 *   0x0822b2b8  strb r2, [r4]
 *   0x0822b2ba  adds r3, #1
 *   0x0822b2bc  b #0x822b286
 *   0x0822b2be  ldrb r5, [r0, r2]
 *   0x0822b2c0  and r5, r5, #0xdf
 *   0x0822b2c4  cmp r5, #0x41
 *   0x0822b2c6  bne #0x822b2d4
 *   0x0822b2c8  add r2, r0
 *   0x0822b2ca  ldrb r2, [r2, #1]
 *   0x0822b2cc  and r2, r2, #0xdf
 *   0x0822b2d0  cmp r2, #0x54
 *   0x0822b2d2  beq #0x822b2d8
 *   0x0822b2d4  adds r4, #1
 *   0x0822b2d6  b #0x822b296
 *   0x0822b2d8  adds r3, #2
 *   0x0822b2da  uxth r3, r3
 *   0x0822b2dc  ldrb r2, [r0, r3]
 *   0x0822b2de  sub.w r4, r2, #0x23
 *   0x0822b2e2  cmp r4, #2
 *   0x0822b2e4  bls #0x822b2f2
 *   0x0822b2e6  sub.w r4, r2, #0x2a
 *   0x0822b2ea  cmp r4, #1
 *   0x0822b2ec  bls #0x822b2f2
 *   0x0822b2ee  cmp r2, #0x5e
 *   0x0822b2f0  bne #0x822b39c
 *   0x0822b2f2  add r2, sp, #0x24
 *   0x0822b2f4  add r1, sp, #0x20
 *   0x0822b2f6  bl #0x822afba
 *   0x0822b2fa  strd r0, r0, [sp, #0x14]
 *   0x0822b2fe  ldr r2, [sp, #0xc]
 *   0x0822b300  ldrb r3, [r2, r0]
 *   0x0822b302  clz r4, r0
 *   0x0822b306  lsrs r4, r4, #5
 *   0x0822b308  cmp r3, #0x3f
 *   0x0822b30a  rsb.w r4, r4, #0
 *   0x0822b30e  bne #0x822b354
 *   0x0822b310  adds r0, #1
 *   0x0822b312  uxth r0, r0
 *   0x0822b314  ldrb r2, [r2, r0]
 *   0x0822b316  cmp r2, #0xd
 *   0x0822b318  bhi #0x822b398
 *   0x0822b31a  movw r3, #0x2401
 *   0x0822b31e  lsrs r3, r2
 *   0x0822b320  tst.w r3, #1
 *   0x0822b324  it ne
 *   0x0822b326  movs r3, #0
 *   0x0822b328  it eq
 *   0x0822b32a  movs r3, #4
 *   0x0822b32c  str r0, [sp, #0x18]
 *   0x0822b32e  strb.w r3, [sp, #0x1c]
 *   0x0822b332  ldr r1, [pc, #0x130]
 *   0x0822b334  ldr r0, [pc, #0x120]
 *   0x0822b336  mov r3, r4
 *   0x0822b338  movs r2, #1
 *   0x0822b33a  bl #0x8309260
 *   0x0822b33e  cmp r4, #0
 *   0x0822b340  bne #0x822b3ee
 *   0x0822b342  movs r6, #0
 *   0x0822b344  ldr.w sl, [pc, #0x128]
 *   0x0822b348  ldr.w sb, [pc, #0x128]
 *   0x0822b34c  mov r5, r6
 *   0x0822b34e  mov.w r4, #-1
 *   0x0822b352  b #0x822b3da
 *   0x0822b354  cmp r3, #0x3d
 *   0x0822b356  bne #0x822b37c
 *   0x0822b358  adds r3, r0, #1
 *   0x0822b35a  uxth r3, r3
 *   0x0822b35c  ldrb r1, [r2, r3]
 *   0x0822b35e  cmp r1, #0x3f
 *   0x0822b360  bne #0x822b392
 *   0x0822b362  adds r0, #2
 *   0x0822b364  uxth r0, r0
 *   0x0822b366  ldrb r2, [r2, r0]
 *   0x0822b368  cmp r2, #0xd
 *   0x0822b36a  bhi #0x822b398
 *   0x0822b36c  movw r3, #0x2401
 *   0x0822b370  lsrs r3, r2
 *   0x0822b372  tst.w r3, #1
 *   0x0822b376  it ne
 *   0x0822b378  movs r3, #3
 *   0x0822b37a  b #0x822b328
 *   0x0822b37c  cmp r3, #0xd
 *   0x0822b37e  bhi #0x822b398
 *   0x0822b380  movw r2, #0x2401
 *   0x0822b384  lsr.w r3, r2, r3
 *   0x0822b388  tst.w r3, #1
 *   0x0822b38c  it ne
 *   0x0822b38e  movs r3, #1
 *   0x0822b390  b #0x822b328
 *   0x0822b392  mov r0, r3
 *   0x0822b394  movs r3, #2
 *   0x0822b396  b #0x822b32c
 *   0x0822b398  movs r3, #4
 *   0x0822b39a  b #0x822b32c
 *   0x0822b39c  str r3, [sp, #0x18]
 *   0x0822b39e  movw r4, #0x2401
 *   0x0822b3a2  movs r3, #2
 *   0x0822b3a4  cmp r1, r3
 *   0x0822b3a6  bne #0x822b3b0
 *   0x0822b3a8  strd r3, r3, [sp, #0x14]
 *   0x0822b3ac  movs r4, #0
 *   0x0822b3ae  b #0x822b332
 *   0x0822b3b0  ldrb r2, [r0, r3]
 *   0x0822b3b2  cmp r2, #0xd
 *   0x0822b3b4  bhi #0x822b3be
 *   0x0822b3b6  lsr.w r2, r4, r2
 *   0x0822b3ba  lsls r2, r2, #0x1f
 *   0x0822b3bc  bmi #0x822b3a8
 *   0x0822b3be  adds r3, #1
 *   0x0822b3c0  b #0x822b3a4
 *   0x0822b3c2  add.w r3, sb, r7, lsl #3
 *   0x0822b3c6  ldr.w fp, [r3, #4]
 *   0x0822b3ca  cbz r4, #0x822b3e4
 *   0x0822b3cc  mov.w r8, #0
 *   0x0822b3d0  uxth.w r2, r8
 *   0x0822b3d4  cmp r2, fp
 *   0x0822b3d6  blo #0x822b410
 *   0x0822b3d8  adds r6, #1
 *   0x0822b3da  ldr.w r3, [sl]
 *   0x0822b3de  uxth r7, r6
 *   0x0822b3e0  cmp r7, r3
 *   0x0822b3e2  blo #0x822b3c2
 *   0x0822b3e4  cbz r5, #0x822b3ee
 *   0x0822b3e6  cbnz r4, #0x822b3ee
 *   0x0822b3e8  ldr r3, [r5, #4]
 *   0x0822b3ea  add r0, sp, #0xc
 *   0x0822b3ec  blx r3
 *   0x0822b3ee  ldr r1, [pc, #0x78]
 *   0x0822b3f0  ldr r0, [pc, #0x64]
 *   0x0822b3f2  mov r3, r4
 *   0x0822b3f4  movs r2, #1
 *   0x0822b3f6  bl #0x8309260
 *   0x0822b3fa  cmp r4, #0
 *   0x0822b3fc  beq.w #0x822b272
 *   0x0822b400  ldr r0, [pc, #0x68]
 *   0x0822b402  bl #0x81cb184
 *   0x0822b406  mov r1, r0
 *   0x0822b408  ldr r0, [pc, #0x60]
 *   0x0822b40a  bl #0x822baa8
 *   0x0822b40e  b #0x822b272
 *   0x0822b410  ldr.w r3, [sb, r7, lsl #3]
 *   0x0822b414  ldr r1, [sp, #0x20]
 *   0x0822b416  add.w r5, r3, r2, lsl #4
 *   0x0822b41a  lsls r0, r2, #4
 *   0x0822b41c  ldr r2, [r5, #8]
 *   0x0822b41e  cmp r1, r2
 *   0x0822b420  beq #0x822b42a
 *   0x0822b422  add.w r8, r8, #1
 *   0x0822b426  movs r5, #0
 *   0x0822b428  b #0x822b3d0
 *   0x0822b42a  ldr r2, [r5, #0xc]
 *   0x0822b42c  ldr r1, [sp, #0x24]
 *   0x0822b42e  cmp r1, r2
 *   0x0822b430  bne #0x822b422
 *   0x0822b432  ldr r1, [r3, r0]
 *   0x0822b434  ldr r2, [sp, #0x14]
 *   0x0822b436  ldr r0, [sp, #0xc]
 *   0x0822b438  bl #0x8306434
 *   0x0822b43c  cmp r0, #0
 *   0x0822b43e  bne #0x822b422
 *   0x0822b440  mov r4, r0
 *   0x0822b442  b #0x822b3d8
 *   0x0822b444  mov.w r4, #-1
 *   0x0822b448  b #0x822b272
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822ae5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822afba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822baa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0822b20c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822b20c;
L0822b20c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b444;
L0822b21a:
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0831164Cu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r1 = r0 & 0xFFFFu;
    r0 = r4;
    r0 = ext_0822ae5c(r0, r1, r2, r3);
    r3 = 0x08311667u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r2 = 0x02B2u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0831167Du;
    r0 = 0x08339024u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r4;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 956));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & 0x000000DFu);
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    if (!fZ) goto L0822b25c;
L0822b24e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r2 = (r2 & 0x000000DFu);
    { int64_t _d = (int64_t)(r2) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000054u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b25c;
L0822b258:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b262;
L0822b25c:
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b262;
L0822b260:
    if (r3 != 0) goto L0822b27a;
L0822b262:
    r0 = 0x08313347u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x08313347u;
    r0 = ext_0822baa8(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822b272:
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
L0822b27a:
    r1 = 0x06091237u;
    r0 = 0x08339024u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822b286:
    r0 = *(volatile uint32_t *)((_frame + 956));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4);
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b2a4;
L0822b28e:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822b29e;
L0822b292:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0822b296:
    r3 = r4 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    if (!fC) goto L0822b2be;
L0822b29e:
    r4 = 0xFFFFFFFFu;
    goto L0822b332;
L0822b2a4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    { int64_t _d = (int64_t)(r2) - (0x0000003Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000003Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 + r3;
    if (fZ) goto L0822b28e;
L0822b2ae:
    r1 = r2 - 0x00000061u;
    { int64_t _d = (int64_t)(r1) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000019u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = r2 - 0x00000020u;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0822b286;
L0822b2be:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2));
    r5 = (r5 & 0x000000DFu);
    { int64_t _d = (int64_t)(r5) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000041u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b2d4;
L0822b2c8:
    r2 = r2 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r2 = (r2 & 0x000000DFu);
    { int64_t _d = (int64_t)(r2) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000054u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b2d8;
L0822b2d4:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0822b296;
L0822b2d8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r4 = r2 - 0x00000023u;
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822b2f2;
L0822b2e6:
    r4 = r2 - 0x0000002Au;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822b2f2;
L0822b2ee:
    { int64_t _d = (int64_t)(r2) - (0x0000005Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000005Eu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b39c;
L0822b2f2:
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_0822afba(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r0;
    r2 = *(volatile uint32_t *)((_frame + 956));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r4 = sh_lsr(r4, 0x00000005u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u - r4;
    if (!fZ) goto L0822b354;
L0822b310:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 & 0xFFFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b398;
L0822b31a:
    r3 = 0x2401u;
    r3 = sh_lsr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000000u;
    }
L0822b328:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000004u;
    }
L0822b32c:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
L0822b332:
    r1 = 0x06091272u;
    r0 = 0x08339024u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b3ee;
L0822b342:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x142353B0u;
    r9 = 0x14235310u;
    r5 = r6;
    r4 = 0xFFFFFFFFu;
    goto L0822b3da;
L0822b354:
    { int64_t _d = (int64_t)(r3) - (0x0000003Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b37c;
L0822b358:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    { int64_t _d = (int64_t)(r1) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000003Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b392;
L0822b362:
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 & 0xFFFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b398;
L0822b36c:
    r3 = 0x2401u;
    r3 = sh_lsr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000003u;
    }
    goto L0822b328;
L0822b37c:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b398;
L0822b380:
    r2 = 0x2401u;
    r3 = r2 >> (r3 & 0xFFu);
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    goto L0822b328;
L0822b392:
    r0 = r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b32c;
L0822b398:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b32c;
L0822b39c:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r4 = 0x2401u;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822b3a4:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b3b0;
L0822b3a8:
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b332;
L0822b3b0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b3be;
L0822b3b6:
    r2 = r4 >> (r2 & 0xFFu);
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0822b3a8;
L0822b3be:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0822b3a4;
L0822b3c2:
    r3 = r9 + sh_lsl(r7, 3u);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r4 == 0) goto L0822b3e4;
L0822b3cc:
    r8 = 0x00000000u;
L0822b3d0:
    r2 = r8 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r11)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822b410;
L0822b3d8:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0822b3da:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r7 = r6 & 0xFFFFu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822b3c2;
L0822b3e4:
    if (r5 == 0) goto L0822b3ee;
L0822b3e6:
    if (r4 != 0) goto L0822b3ee;
L0822b3e8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L0822b3ee:
    r1 = 0x060912B0u;
    r0 = 0x08339024u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b272;
L0822b400:
    r0 = 0x083127E1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x083127E1u;
    r0 = ext_0822baa8(r0, r1, r2, r3);
    goto L0822b272;
L0822b410:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r7 << 3)));
    r1 = *(volatile uint32_t *)((_frame + 976));
    r5 = r3 + sh_lsl(r2, 4u);
    r0 = sh_lsl(r2, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b42a;
L0822b422:
    r8 = r8 + 0x00000001u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b3d0;
L0822b42a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b422;
L0822b432:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r0));
    r2 = *(volatile uint32_t *)((_frame + 964));
    r0 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b422;
L0822b440:
    r4 = r0;
    goto L0822b3d8;
L0822b444:
    r4 = 0xFFFFFFFFu;
    goto L0822b272;
    return r0;
}
