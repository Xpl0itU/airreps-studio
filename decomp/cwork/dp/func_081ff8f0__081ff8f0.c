/*
 * func_081ff8f0 — S865 CM4 image, flash 0x081FF8F0, 378 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ff8f0  push.w {r4, r5, r6, r7, r8, lr}
 *   0x081ff8f4  sub sp, #0x28
 *   0x081ff8f6  movs r4, #0
 *   0x081ff8f8  str r4, [sp, #0x18]
 *   0x081ff8fa  strh.w r4, [sp, #0x1c]
 *   0x081ff8fe  mov r6, r0
 *   0x081ff900  cbnz r0, #0x81ff914
 *   0x081ff902  ldr r1, [pc, #0x168]
 *   0x081ff904  mov r2, r0
 *   0x081ff906  ldr r0, [pc, #0x168]
 *   0x081ff908  bl #0x8309260
 *   0x081ff90c  ldr r0, [pc, #0x164]
 *   0x081ff90e  add sp, #0x28
 *   0x081ff910  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x081ff914  movs r2, #6
 *   0x081ff916  mov r1, r0
 *   0x081ff918  add r0, sp, #0x18
 *   0x081ff91a  bl #0x820c214
 *   0x081ff91e  mov r2, r0
 *   0x081ff920  cbnz r0, #0x81ff926
 *   0x081ff922  ldr r1, [pc, #0x154]
 *   0x081ff924  b #0x81ff906
 *   0x081ff926  movs r0, #2
 *   0x081ff928  bl #0x822002c
 *   0x081ff92c  cmp r0, #1
 *   0x081ff92e  bhi #0x81ff93e
 *   0x081ff930  ldr r0, [pc, #0x13c]
 *   0x081ff932  ldr r1, [pc, #0x148]
 *   0x081ff934  mov r2, r4
 *   0x081ff936  bl #0x8309260
 *   0x081ff93a  ldr r0, [pc, #0x144]
 *   0x081ff93c  b #0x81ff90e
 *   0x081ff93e  ldr r2, [r6, #8]
 *   0x081ff940  cbnz r2, #0x81ff946
 *   0x081ff942  ldr r1, [pc, #0x140]
 *   0x081ff944  b #0x81ff906
 *   0x081ff946  str r2, [sp, #0x14]
 *   0x081ff948  ldrb r3, [r6]
 *   0x081ff94a  str r3, [sp, #0x10]
 *   0x081ff94c  ldrb r3, [r6, #1]
 *   0x081ff94e  str r3, [sp, #0xc]
 *   0x081ff950  ldrb r3, [r6, #2]
 *   0x081ff952  str r3, [sp, #8]
 *   0x081ff954  ldrb r3, [r6, #3]
 *   0x081ff956  str r3, [sp, #4]
 *   0x081ff958  ldrb r3, [r6, #4]
 *   0x081ff95a  str r3, [sp]
 *   0x081ff95c  ldrb r3, [r6, #5]
 *   0x081ff95e  ldr r1, [pc, #0x128]
 *   0x081ff960  ldr r0, [pc, #0x10c]
 *   0x081ff962  movs r2, #7
 *   0x081ff964  bl #0x8309260
 *   0x081ff968  bl #0x820c25e
 *   0x081ff96c  bl #0x8221b84
 *   0x081ff970  tst.w r0, #0x30
 *   0x081ff974  beq #0x81ff990
 *   0x081ff976  bl #0x821e998
 *   0x081ff97a  mov r1, r0
 *   0x081ff97c  movs r0, #1
 *   0x081ff97e  bl #0x81fed7c
 *   0x081ff982  cbz r0, #0x81ff990
 *   0x081ff984  ldrb r3, [r0, #0x12]
 *   0x081ff986  cmp r3, #3
 *   0x081ff988  bls #0x81ff990
 *   0x081ff98a  bl #0x820c262
 *   0x081ff98e  b #0x81ffa2e
 *   0x081ff990  mov r1, r6
 *   0x081ff992  movs r0, #1
 *   0x081ff994  bl #0x81fed7c
 *   0x081ff998  ldr r5, [r6, #8]
 *   0x081ff99a  mov r4, r0
 *   0x081ff99c  cbnz r0, #0x81ff9da
 *   0x081ff99e  str r0, [sp, #0x20]
 *   0x081ff9a0  strh.w r0, [sp, #0x24]
 *   0x081ff9a4  mov r7, r0
 *   0x081ff9a6  add r1, sp, #0x20
 *   0x081ff9a8  movs r0, #1
 *   0x081ff9aa  bl #0x81fed7c
 *   0x081ff9ae  mov r4, r0
 *   0x081ff9b0  cbnz r0, #0x81ff9c4
 *   0x081ff9b2  bl #0x820c262
 *   0x081ff9b6  ldr r0, [pc, #0xb8]
 *   0x081ff9b8  ldr r1, [pc, #0xd0]
 *   0x081ff9ba  mov r2, r4
 *   0x081ff9bc  bl #0x8309260
 *   0x081ff9c0  ldr r0, [pc, #0xcc]
 *   0x081ff9c2  b #0x81ff90e
 *   0x081ff9c4  movs r2, #0x34
 *   0x081ff9c6  mov r1, r7
 *   0x081ff9c8  bl #0x820c1fc
 *   0x081ff9cc  movs r2, #6
 *   0x081ff9ce  mov r1, r6
 *   0x081ff9d0  add.w r0, r4, #0xc
 *   0x081ff9d4  bl #0x820c1e6
 *   0x081ff9d8  strb r7, [r4, #0x12]
 *   0x081ff9da  ldrb.w r3, [r4, #0x24]
 *   0x081ff9de  lsls r3, r3, #0x1c
 *   0x081ff9e0  bpl #0x81ff9f4
 *   0x081ff9e2  bl #0x820c262
 *   0x081ff9e6  ldr r0, [pc, #0x88]
 *   0x081ff9e8  ldr r1, [pc, #0xa8]
 *   0x081ff9ea  movs r2, #0
 *   0x081ff9ec  bl #0x8309260
 *   0x081ff9f0  ldr r0, [pc, #0xa4]
 *   0x081ff9f2  b #0x81ff90e
 *   0x081ff9f4  mov r0, r4
 *   0x081ff9f6  bl #0x81febb0
 *   0x081ff9fa  ldr r0, [pc, #0xa0]
 *   0x081ff9fc  movs r2, #6
 *   0x081ff9fe  add.w r1, r4, #0xc
 *   0x081ffa02  bl #0x81ff7fc
 *   0x081ffa06  ldr r3, [r4, #0x18]
 *   0x081ffa08  ldr r0, [r4, #0x20]
 *   0x081ffa0a  orrs r0, r3
 *   0x081ffa0c  bic.w r0, r5, r0
 *   0x081ffa10  ldr r3, [r4, #0x1c]
 *   0x081ffa12  ldr r5, [r6, #8]
 *   0x081ffa14  ands r5, r3
 *   0x081ffa16  orrs r5, r0
 *   0x081ffa18  bne #0x81ffa32
 *   0x081ffa1a  bl #0x820c262
 *   0x081ffa1e  ldr r3, [r4, #0x20]
 *   0x081ffa20  str r3, [sp]
 *   0x081ffa22  ldr r3, [r4, #0x18]
 *   0x081ffa24  ldr r1, [pc, #0x78]
 *   0x081ffa26  ldr r0, [pc, #0x48]
 *   0x081ffa28  movs r2, #2
 *   0x081ffa2a  bl #0x8309260
 *   0x081ffa2e  movs r0, #0
 *   0x081ffa30  b #0x81ff90e
 *   0x081ffa32  ldr r0, [r4, #0x2c]
 *   0x081ffa34  ldr r3, [r4, #0x30]
 *   0x081ffa36  orrs r0, r5
 *   0x081ffa38  str r0, [r4, #0x2c]
 *   0x081ffa3a  ldrb r0, [r4, #0x12]
 *   0x081ffa3c  bic.w r3, r3, r5
 *   0x081ffa40  str r3, [r4, #0x30]
 *   0x081ffa42  cbnz r0, #0x81ffa4e
 *   0x081ffa44  movs r2, #2
 *   0x081ffa46  strb r2, [r4, #0x12]
 *   0x081ffa48  mov r1, r4
 *   0x081ffa4a  bl #0x81febf4
 *   0x081ffa4e  ldr r2, [r6, #8]
 *   0x081ffa50  ldr r3, [r4, #0x28]
 *   0x081ffa52  orrs r3, r2
 *   0x081ffa54  str r3, [r4, #0x28]
 *   0x081ffa56  mov r0, r4
 *   0x081ffa58  bl #0x81febb0
 *   0x081ffa5c  ldr r2, [pc, #0x44]
 *   0x081ffa5e  ldr r0, [pc, #0x48]
 *   0x081ffa60  movs r3, #0
 *   0x081ffa62  movs r1, #1
 *   0x081ffa64  bl #0x82011d4
 *   0x081ffa68  b #0x81ff98a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c262(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081ff8f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff8f0;
L081ff8f0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r4;
    r6 = r0;
    if (r0 != 0) goto L081ff914;
L081ff902:
    r1 = 0x060600C2u;
    r2 = r0;
L081ff906:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200002u;
L081ff90e:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff914:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L081ff926;
L081ff922:
    r1 = 0x060600FCu;
    goto L081ff906;
L081ff926:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ff93e;
L081ff930:
    r0 = 0x08338C50u;
    r1 = 0x06060139u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200000u;
    goto L081ff90e;
L081ff93e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r2 != 0) goto L081ff946;
L081ff942:
    r1 = 0x0606017Bu;
    goto L081ff906;
L081ff946:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r1 = 0x060601B7u;
    r0 = 0x08338C50u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c25e(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    _res = (r0 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff990;
L081ff976:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    if (r0 == 0) goto L081ff990;
L081ff984:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ff990;
L081ff98a:
    r0 = ext_0820c262(r0, r1, r2, r3);
    goto L081ffa2e;
L081ff990:
    r1 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r4 = r0;
    if (r0 != 0) goto L081ff9da;
L081ff99e:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r0;
    r7 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081ff9c4;
L081ff9b2:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x08338C50u;
    r1 = 0x06060224u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200007u;
    goto L081ff90e;
L081ff9c4:
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r4 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r7;
L081ff9da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081ff9f4;
L081ff9e2:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x08338C50u;
    r1 = 0x06060263u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF820000Au;
    goto L081ff90e;
L081ff9f4:
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r0 = 0xF8210003u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r5 & ~r0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = (r5 & r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r5 | r0);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffa32;
L081ffa1a:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = 0x060602ABu;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffa2e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ff90e;
L081ffa32:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = (r0 | r5);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r3 = (r3 & ~r5);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    if (r0 != 0) goto L081ffa4e;
L081ffa44:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r2;
    r1 = r4;
    r0 = ext_081febf4(r0, r1, r2, r3);
L081ffa4e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r2 = 0x08200391u;
    r0 = 0x88040001u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082011d4(r0, r1, r2, r3);
    goto L081ff98a;
    return r0;
}
