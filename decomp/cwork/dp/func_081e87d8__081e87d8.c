/*
 * func_081e87d8 — S865 CM4 image, flash 0x081E87D8, 614 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e87d8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081e87dc  vpush {d8}
 *   0x081e87e0  ldr.w r8, [pc, #0x264]
 *   0x081e87e4  sub sp, #0xc
 *   0x081e87e6  mov.w sl, #0x1c
 *   0x081e87ea  ldr.w r3, [r8, #8]
 *   0x081e87ee  str r0, [sp]
 *   0x081e87f0  mul sl, sl, r0
 *   0x081e87f4  mov sb, r1
 *   0x081e87f6  ldr r0, [pc, #0x248]
 *   0x081e87f8  ldr.w r7, [r3, sl]
 *   0x081e87fc  movs r1, #0
 *   0x081e87fe  add.w r5, r3, sl
 *   0x081e8802  bl #0x81e5f40
 *   0x081e8806  bl #0x81e5f90
 *   0x081e880a  movs r2, #0
 *   0x081e880c  ldr r4, [r5, #0x18]
 *   0x081e880e  ldr.w lr, [r7, #8]
 *   0x081e8812  str.w r8, [sp, #4]
 *   0x081e8816  vmov s16, r0
 *   0x081e881a  movs r1, #0
 *   0x081e881c  movs r0, #0
 *   0x081e881e  mov ip, r2
 *   0x081e8820  mov.w r8, #0xc
 *   0x081e8824  cmp ip, lr
 *   0x081e8826  bne #0x81e8836
 *   0x081e8828  cbnz r2, #0x81e8850
 *   0x081e882a  mov.w ip, #0xc
 *   0x081e882e  cmp r2, lr
 *   0x081e8830  bne #0x81e888c
 *   0x081e8832  movs r3, #0
 *   0x081e8834  b #0x81e8852
 *   0x081e8836  ldr r3, [r5, #0x14]
 *   0x081e8838  mla r3, r8, ip, r3
 *   0x081e883c  ldr r6, [r3, #4]
 *   0x081e883e  cbnz r6, #0x81e884a
 *   0x081e8840  ldr r3, [r3, #8]
 *   0x081e8842  adds r0, r0, r3
 *   0x081e8844  adc r1, r1, #0
 *   0x081e8848  adds r2, #1
 *   0x081e884a  add.w ip, ip, #1
 *   0x081e884e  b #0x81e8824
 *   0x081e8850  asrs r3, r2, #0x1f
 *   0x081e8852  bl #0x81cae38
 *   0x081e8856  movs r2, #0x63
 *   0x081e8858  mov r3, r1
 *   0x081e885a  umull r0, r1, r0, r2
 *   0x081e885e  mla r1, r2, r3, r1
 *   0x081e8862  movs r2, #0x64
 *   0x081e8864  movs r3, #0
 *   0x081e8866  bl #0x81cae38
 *   0x081e886a  mov.w ip, #0
 *   0x081e886e  mov r2, r0
 *   0x081e8870  mov r3, r1
 *   0x081e8872  mov lr, ip
 *   0x081e8874  mov.w r8, #0xc
 *   0x081e8878  ldr r1, [r7, #8]
 *   0x081e887a  cmp r1, lr
 *   0x081e887c  bhi #0x81e889e
 *   0x081e887e  cmp.w ip, #0
 *   0x081e8882  beq #0x81e88cc
 *   0x081e8884  movs r3, #0
 *   0x081e8886  mov.w lr, #0xc
 *   0x081e888a  b #0x81e88fc
 *   0x081e888c  ldr r3, [r5, #0x14]
 *   0x081e888e  mla r3, ip, r2, r3
 *   0x081e8892  adds r2, #1
 *   0x081e8894  ldr r3, [r3, #8]
 *   0x081e8896  adds r0, r0, r3
 *   0x081e8898  adc r1, r1, #0
 *   0x081e889c  b #0x81e882e
 *   0x081e889e  cmp.w sb, #2
 *   0x081e88a2  bhi #0x81e88c8
 *   0x081e88a4  ldr r1, [r5, #0x14]
 *   0x081e88a6  mla r1, r8, lr, r1
 *   0x081e88aa  ldr r0, [r1, #4]
 *   0x081e88ac  cbnz r0, #0x81e88c2
 *   0x081e88ae  ldr r0, [r1, #8]
 *   0x081e88b0  movs r1, #0
 *   0x081e88b2  cmp r1, r3
 *   0x081e88b4  it eq
 *   0x081e88b6  cmp r0, r2
 *   0x081e88b8  itt lo
 *   0x081e88ba  str.w lr, [r4, ip, lsl #2]
 *   0x081e88be  add.w ip, ip, #1
 *   0x081e88c2  add.w lr, lr, #1
 *   0x081e88c6  b #0x81e8878
 *   0x081e88c8  mov.w ip, #0
 *   0x081e88cc  movs r3, #0
 *   0x081e88ce  movs r1, #0xc
 *   0x081e88d0  b #0x81e8980
 *   0x081e88d2  ldr.w sb, [r5, #0x14]
 *   0x081e88d6  ldr.w r8, [r4, r3, lsl #2]
 *   0x081e88da  mla r2, lr, r8, sb
 *   0x081e88de  mov r0, r3
 *   0x081e88e0  ldr.w fp, [r2, #8]
 *   0x081e88e4  mov r2, r3
 *   0x081e88e6  cmp r2, ip
 *   0x081e88e8  bne #0x81e8956
 *   0x081e88ea  cmp r3, r0
 *   0x081e88ec  ittt ne
 *   0x081e88ee  ldr.w r2, [r4, r0, lsl #2]
 *   0x081e88f2  str.w r8, [r4, r0, lsl #2]
 *   0x081e88f6  str.w r2, [r4, r3, lsl #2]
 *   0x081e88fa  adds r3, #1
 *   0x081e88fc  cmp r3, ip
 *   0x081e88fe  blt #0x81e88d2
 *   0x081e8900  cmp.w ip, #0
 *   0x081e8904  beq #0x81e88cc
 *   0x081e8906  movs r3, #0
 *   0x081e8908  movs r7, #0xc
 *   0x081e890a  cmp r3, ip
 *   0x081e890c  blt #0x81e8988
 *   0x081e890e  ldr r3, [sp, #4]
 *   0x081e8910  ldr r3, [r3, #8]
 *   0x081e8912  ldr.w r8, [r3, sl]
 *   0x081e8916  add.w r7, r3, sl
 *   0x081e891a  movs r3, #0
 *   0x081e891c  mov r1, r3
 *   0x081e891e  mov r5, r3
 *   0x081e8920  mov.w sb, #0xc
 *   0x081e8924  cmp ip, r5
 *   0x081e8926  ble #0x81e89d4
 *   0x081e8928  ldr.w r0, [r4, r5, lsl #2]
 *   0x081e892c  ldr.w lr, [r7, #0x14]
 *   0x081e8930  ldr.w r2, [r8, #4]
 *   0x081e8934  mul r0, sb, r0
 *   0x081e8938  add.w sl, lr, r0
 *   0x081e893c  ldrh.w r0, [lr, r0]
 *   0x081e8940  ldrh.w sl, [sl, #2]
 *   0x081e8944  subs r2, #0xc
 *   0x081e8946  add r0, sl
 *   0x081e8948  subs r0, r2, r0
 *   0x081e894a  bne #0x81e89ca
 *   0x081e894c  adds r3, #1
 *   0x081e894e  adds r5, #1
 *   0x081e8950  cmp r5, #3
 *   0x081e8952  bne #0x81e8924
 *   0x081e8954  b #0x81e89d4
 *   0x081e8956  ldr.w r1, [r4, r2, lsl #2]
 *   0x081e895a  mla r1, lr, r1, sb
 *   0x081e895e  ldr r1, [r1, #8]
 *   0x081e8960  cmp fp, r1
 *   0x081e8962  itt hi
 *   0x081e8964  mov r0, r2
 *   0x081e8966  mov fp, r1
 *   0x081e8968  adds r2, #1
 *   0x081e896a  b #0x81e88e6
 *   0x081e896c  ldr r2, [r5, #0x14]
 *   0x081e896e  mla r2, r1, r3, r2
 *   0x081e8972  ldr r2, [r2, #4]
 *   0x081e8974  cbnz r2, #0x81e897e
 *   0x081e8976  str.w r3, [r4, ip, lsl #2]
 *   0x081e897a  add.w ip, ip, #1
 *   0x081e897e  adds r3, #1
 *   0x081e8980  ldr r2, [r7, #8]
 *   0x081e8982  cmp r2, r3
 *   0x081e8984  bhi #0x81e896c
 *   0x081e8986  b #0x81e8906
 *   0x081e8988  ldr.w r8, [r5, #0x14]
 *   0x081e898c  ldr.w lr, [r4, r3, lsl #2]
 *   0x081e8990  mla r2, r7, lr, r8
 *   0x081e8994  mov r0, r3
 *   0x081e8996  ldrh.w sb, [r2, #2]
 *   0x081e899a  mov r2, r3
 *   0x081e899c  cmp r2, ip
 *   0x081e899e  bne #0x81e89b4
 *   0x081e89a0  cmp r3, r0
 *   0x081e89a2  ittt ne
 *   0x081e89a4  ldr.w r2, [r4, r0, lsl #2]
 *   0x081e89a8  str.w lr, [r4, r0, lsl #2]
 *   0x081e89ac  str.w r2, [r4, r3, lsl #2]
 *   0x081e89b0  adds r3, #1
 *   0x081e89b2  b #0x81e890a
 *   0x081e89b4  ldr.w r1, [r4, r2, lsl #2]
 *   0x081e89b8  mla r1, r7, r1, r8
 *   0x081e89bc  ldrh r1, [r1, #2]
 *   0x081e89be  cmp sb, r1
 *   0x081e89c0  itt lt
 *   0x081e89c2  mov r0, r2
 *   0x081e89c4  mov sb, r1
 *   0x081e89c6  adds r2, #1
 *   0x081e89c8  b #0x81e899c
 *   0x081e89ca  cmp r3, #0
 *   0x081e89cc  bgt #0x81e89d4
 *   0x081e89ce  add r1, r0
 *   0x081e89d0  cmp r1, r2
 *   0x081e89d2  bls #0x81e894e
 *   0x081e89d4  ldr.w fp, [pc, #0x74]
 *   0x081e89d8  mov.w sb, #0
 *   0x081e89dc  mov.w sl, #0xc
 *   0x081e89e0  cmp sb, r5
 *   0x081e89e2  blt #0x81e8a10
 *   0x081e89e4  mov r2, r5
 *   0x081e89e6  mov r1, r4
 *   0x081e89e8  ldr r0, [sp]
 *   0x081e89ea  bl #0x81e8680
 *   0x081e89ee  bl #0x81e5f90
 *   0x081e89f2  mov r1, r0
 *   0x081e89f4  vmov r0, s16
 *   0x081e89f8  bl #0x81e5fa4
 *   0x081e89fc  mov r2, r0
 *   0x081e89fe  ldr r0, [pc, #0x44]
 *   0x081e8a00  movs r1, #1
 *   0x081e8a02  add sp, #0xc
 *   0x081e8a04  vpop {d8}
 *   0x081e8a08  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081e8a0c  b.w #0x81e5f40
 *   0x081e8a10  ldr.w r2, [r4, sb, lsl #2]
 *   0x081e8a14  ldr r0, [r7, #0x14]
 *   0x081e8a16  ldr.w r3, [r8, #4]
 *   0x081e8a1a  mul r1, sl, r2
 *   0x081e8a1e  add.w ip, r0, r1
 *   0x081e8a22  subs r3, #0xc
 *   0x081e8a24  ldrh.w ip, [ip, #2]
 *   0x081e8a28  ldrh r1, [r0, r1]
 *   0x081e8a2a  sub.w r3, r3, ip
 *   0x081e8a2e  subs r3, r3, r1
 *   0x081e8a30  mov r0, fp
 *   0x081e8a32  movs r1, #2
 *   0x081e8a34  bl #0x81e5f40
 *   0x081e8a38  add.w sb, sb, #1
 *   0x081e8a3c  b #0x81e89e0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5fa4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8680(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_081e87d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081e87d8;
L081e87d8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r8 = 0x14230368u;
    r10 = 0x0000001Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r10 = r10 * r0;
    r9 = r1;
    r0 = 0x0601C32Au;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 + r10;
    r0 = ext_081e5f40(r0, r1, r2, r3);
    r0 = ext_081e5f90(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r8;
    s16 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r2;
    r8 = 0x0000000Cu;
L081e8824:
    { int64_t _d = (int64_t)(r12) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (lr_)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e8836;
L081e8828:
    if (r2 != 0) goto L081e8850;
L081e882a:
    r12 = 0x0000000Cu;
L081e882e:
    { int64_t _d = (int64_t)(r2) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (lr_)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e888c;
L081e8832:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e8852;
L081e8836:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = r8 * r12 + r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r6 != 0) goto L081e884a;
L081e8840:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L081e884a:
    r12 = r12 + 0x00000001u;
    goto L081e8824;
L081e8850:
    r3 = sh_asr(r2, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L081e8852:
    r0 = ext_081cae38(r0, r1, r2, r3);
    r2 = 0x00000063u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r2; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r1 = r2 * r3 + r1;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cae38(r0, r1, r2, r3);
    r12 = 0x00000000u;
    r2 = r0;
    r3 = r1;
    lr_ = r12;
    r8 = 0x0000000Cu;
L081e8878:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r1) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (lr_)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e889e;
L081e887e:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e88cc;
L081e8884:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = 0x0000000Cu;
    goto L081e88fc;
L081e888c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = r12 * r2 + r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L081e882e;
L081e889e:
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e88c8;
L081e88a4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r1 = r8 * lr_ + r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    if (r0 != 0) goto L081e88c2;
L081e88ae:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r0) - (r2);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r12 << 2))) = (uint32_t)lr_;
    }
    if (!fC) {
        r12 = r12 + 0x00000001u;
    }
L081e88c2:
    lr_ = lr_ + 0x00000001u;
    goto L081e8878;
L081e88c8:
    r12 = 0x00000000u;
L081e88cc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e8980;
L081e88d2:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
    r2 = lr_ * r8 + r9;
    r0 = r3;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r2 = r3;
L081e88e6:
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e8956;
L081e88ea:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r0 << 2)));
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r0 << 2))) = (uint32_t)r8;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2))) = (uint32_t)r2;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L081e88fc:
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e88d2;
L081e8900:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e88cc;
L081e8906:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x0000000Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e890a:
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e8988;
L081e890e:
    r3 = *(volatile uint32_t *)((_frame + 972));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r7 = r3 + r10;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r5 = r3;
    r9 = 0x0000000Cu;
L081e8924:
    { int64_t _d = (int64_t)(r12) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r5)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L081e89d4;
L081e8928:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r5 << 2)));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r0 = r9 * r0;
    r10 = lr_ + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + r0));
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 2));
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r0 + r10;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L081e89ca;
L081e894c:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L081e894e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e8924;
L081e8954:
    goto L081e89d4;
L081e8956:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r2 << 2)));
    r1 = lr_ * r1 + r9;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    { int64_t _d = (int64_t)(r11) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r1)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = r2;
    }
    if ((fC && !fZ)) {
        r11 = r1;
    }
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081e88e6;
L081e896c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = r1 * r3 + r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    if (r2 != 0) goto L081e897e;
L081e8976:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r12 << 2))) = (uint32_t)r3;
    r12 = r12 + 0x00000001u;
L081e897e:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L081e8980:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e896c;
L081e8986:
    goto L081e8906;
L081e8988:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
    r2 = r7 * lr_ + r8;
    r0 = r3;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    r2 = r3;
L081e899c:
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e89b4;
L081e89a0:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r0 << 2)));
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r0 << 2))) = (uint32_t)lr_;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2))) = (uint32_t)r2;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L081e890a;
L081e89b4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r2 << 2)));
    r1 = r7 * r1 + r8;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    { int64_t _d = (int64_t)(r9) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r1)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = r2;
    }
    if ((fN != fV)) {
        r9 = r1;
    }
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081e899c;
L081e89ca:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081e89d4;
L081e89ce:
    r1 = r1 + r0;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e894e;
L081e89d4:
    r11 = 0x0601C361u;
    r9 = 0x00000000u;
    r10 = 0x0000000Cu;
L081e89e0:
    { int64_t _d = (int64_t)(r9) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r5)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e8a10;
L081e89e4:
    r2 = r5;
    r1 = r4;
    r0 = *(volatile uint32_t *)((_frame + 968));
    r0 = ext_081e8680(r0, r1, r2, r3);
    r0 = ext_081e5f90(r0, r1, r2, r3);
    r1 = r0;
    r0 = s16;
    r0 = ext_081e5fa4(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0601BA53u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081e5f40(r0, r1, r2, r3);
L081e8a10:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r9 << 2)));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r1 = r10 * r2;
    r12 = r0 + r1;
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1));
    r3 = r3 - r12;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r11;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f40(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
    goto L081e89e0;
    return r0;
}
