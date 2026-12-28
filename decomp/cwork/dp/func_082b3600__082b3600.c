/*
 * func_082b3600 — S865 CM4 image, flash 0x082B3600, 610 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082b3600  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082b3604  ldr r6, [pc, #0x25c]
 *   0x082b3606  ldr r4, [r6]
 *   0x082b3608  mov r5, r0
 *   0x082b360a  add.w r7, r4, #0x20c
 *   0x082b360e  mov.w r8, #1
 *   0x082b3612  mov.w sb, #5
 *   0x082b3616  ldrb r3, [r5]
 *   0x082b3618  cmp r3, #5
 *   0x082b361a  bhi.w #0x82b3854
 *   0x082b361e  tbh [pc, r3, lsl #1]
 *   0x082b362e  ldrb r1, [r4, #5]
 *   0x082b3630  cmp r1, #1
 *   0x082b3632  bne #0x82b3676
 *   0x082b3634  ldrb.w r3, [r4, #0x9f]
 *   0x082b3638  lsls r2, r3, #0x1e
 *   0x082b363a  bmi #0x82b3676
 *   0x082b363c  add.w r5, r4, #0x190
 *   0x082b3640  mov r0, r5
 *   0x082b3642  bl #0x82af598
 *   0x082b3646  cbnz r0, #0x82b365e
 *   0x082b3648  movs r1, #0x1c
 *   0x082b364a  mov r0, r5
 *   0x082b364c  bl #0x82af598
 *   0x082b3650  cbnz r0, #0x82b365e
 *   0x082b3652  ldr r1, [pc, #0x214]
 *   0x082b3654  ldr r0, [pc, #0x214]
 *   0x082b3656  movw r2, #0x369
 *   0x082b365a  bl #0x8267dd4
 *   0x082b365e  ldrb r2, [r4, #5]
 *   0x082b3660  ldrb r0, [r4, #4]
 *   0x082b3662  movs r1, #1
 *   0x082b3664  bl #0x829d5d4
 *   0x082b3668  cmp r0, #0
 *   0x082b366a  bne.w #0x82b3850
 *   0x082b366e  movs r0, #2
 *   0x082b3670  add sp, #0xc
 *   0x082b3672  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082b3676  movs r3, #0x38
 *   0x082b3678  add.w r2, r4, #0xe0
 *   0x082b367c  movs r1, #1
 *   0x082b367e  mov r0, r4
 *   0x082b3680  bl #0x82b00aa
 *   0x082b3684  cmp r0, #0
 *   0x082b3686  beq #0x82b366e
 *   0x082b3688  ldr.w r0, [r4, #0xe0]
 *   0x082b368c  movs r2, #0x38
 *   0x082b368e  movs r1, #0
 *   0x082b3690  bl #0x82665c0
 *   0x082b3694  strb.w r8, [r5]
 *   0x082b3698  b #0x82b3616
 *   0x082b369a  ldrb r3, [r5, #1]
 *   0x082b369c  cmp r3, #0
 *   0x082b369e  bne #0x82b372a
 *   0x082b36a0  ldr r0, [r6]
 *   0x082b36a2  movw r1, #0x2013
 *   0x082b36a6  add.w r0, r0, #0x190
 *   0x082b36aa  bl #0x82d2ac4
 *   0x082b36ae  mov sl, r0
 *   0x082b36b0  cbz r0, #0x82b372a
 *   0x082b36b2  add.w fp, r4, #0x190
 *   0x082b36b6  movs r1, #0x1c
 *   0x082b36b8  mov r0, fp
 *   0x082b36ba  bl #0x82d2bc8
 *   0x082b36be  cbnz r0, #0x82b371a
 *   0x082b36c0  ldrb r2, [r4, #5]
 *   0x082b36c2  ldrb r0, [r4, #4]
 *   0x082b36c4  movs r1, #1
 *   0x082b36c6  bl #0x829d61e
 *   0x082b36ca  cbz r0, #0x82b3720
 *   0x082b36cc  ldrh.w r3, [sl]
 *   0x082b36d0  ldr.w r2, [r4, #0xe0]
 *   0x082b36d4  add r3, sl
 *   0x082b36d6  mov r0, sl
 *   0x082b36d8  ldrh.w r1, [r3, #5]
 *   0x082b36dc  strh.w r1, [r2, #3]
 *   0x082b36e0  ldr.w r2, [r4, #0xe0]
 *   0x082b36e4  ldrh.w r1, [r3, #0xb]
 *   0x082b36e8  strh.w r1, [r2, #0xb]
 *   0x082b36ec  ldr.w r2, [r4, #0xe0]
 *   0x082b36f0  ldrh.w r1, [r3, #9]
 *   0x082b36f4  strh.w r1, [r2, #9]
 *   0x082b36f8  ldr.w r2, [r4, #0xe0]
 *   0x082b36fc  ldrh.w r1, [r3, #0xf]
 *   0x082b3700  strh.w r1, [r2, #0x35]
 *   0x082b3704  ldr.w r2, [r4, #0xe0]
 *   0x082b3708  ldrh.w r3, [r3, #0xd]
 *   0x082b370c  strh.w r3, [r2, #0x33]
 *   0x082b3710  bl #0x8309150
 *   0x082b3714  movs r3, #2
 *   0x082b3716  strb r3, [r5]
 *   0x082b3718  b #0x82b3616
 *   0x082b371a  bl #0x8309150
 *   0x082b371e  b #0x82b36b6
 *   0x082b3720  mov r1, sl
 *   0x082b3722  mov r0, fp
 *   0x082b3724  bl #0x83090a0
 *   0x082b3728  b #0x82b366e
 *   0x082b372a  ldrb r3, [r5, #1]
 *   0x082b372c  cmp r3, #0x1b
 *   0x082b372e  beq #0x82b3734
 *   0x082b3730  movs r0, #1
 *   0x082b3732  b #0x82b3670
 *   0x082b3734  movs r1, #0x1c
 *   0x082b3736  add.w r0, r4, #0x190
 *   0x082b373a  bl #0x82d2bc8
 *   0x082b373e  mov sl, r0
 *   0x082b3740  cmp r0, #0
 *   0x082b3742  beq #0x82b3730
 *   0x082b3744  ldr r0, [r6]
 *   0x082b3746  movw r1, #0x2013
 *   0x082b374a  add.w r0, r0, #0x190
 *   0x082b374e  bl #0x82d2ac4
 *   0x082b3752  mov r1, r0
 *   0x082b3754  cbz r0, #0x82b376c
 *   0x082b3756  ldr r0, [r6]
 *   0x082b3758  add.w r0, r0, #0x190
 *   0x082b375c  bl #0x830a0f0
 *   0x082b3760  movs r3, #4
 *   0x082b3762  strb r3, [r5]
 *   0x082b3764  mov r0, sl
 *   0x082b3766  bl #0x8309150
 *   0x082b376a  b #0x82b3616
 *   0x082b376c  ldrh.w r3, [sl]
 *   0x082b3770  ldrh.w r1, [r4, #0x94]
 *   0x082b3774  add r3, sl
 *   0x082b3776  ldrh r2, [r3, #2]
 *   0x082b3778  add.w r3, r1, r2, lsr #1
 *   0x082b377c  subs r3, #1
 *   0x082b377e  sdiv r3, r3, r2
 *   0x082b3782  uxth r3, r3
 *   0x082b3784  cbnz r3, #0x82b37c0
 *   0x082b3786  udiv r3, r2, r1
 *   0x082b378a  mls r1, r1, r3, r2
 *   0x082b378e  uxth r1, r1
 *   0x082b3790  cbnz r1, #0x82b37c4
 *   0x082b3792  uxth r0, r3
 *   0x082b3794  movs r3, #1
 *   0x082b3796  ldr.w r1, [r4, #0xe0]
 *   0x082b379a  muls r3, r2, r3
 *   0x082b379c  sdiv r3, r3, r0
 *   0x082b37a0  strh.w r3, [r1, #3]
 *   0x082b37a4  ldr.w r3, [r4, #0xe0]
 *   0x082b37a8  ldrh.w r2, [r4, #0x98]
 *   0x082b37ac  strh.w r2, [r3, #0xb]
 *   0x082b37b0  ldr.w r3, [r4, #0xe0]
 *   0x082b37b4  ldrh.w r2, [r4, #0x96]
 *   0x082b37b8  strh.w r2, [r3, #9]
 *   0x082b37bc  movs r3, #2
 *   0x082b37be  b #0x82b3762
 *   0x082b37c0  movs r0, #1
 *   0x082b37c2  b #0x82b3796
 *   0x082b37c4  movs r0, #1
 *   0x082b37c6  mov r3, r0
 *   0x082b37c8  b #0x82b3796
 *   0x082b37ca  movs r2, #0
 *   0x082b37cc  mov r1, r5
 *   0x082b37ce  mov r0, r7
 *   0x082b37d0  bl #0x82d32dc
 *   0x082b37d4  movs r3, #3
 *   0x082b37d6  strb r3, [r5]
 *   0x082b37d8  b #0x82b3730
 *   0x082b37da  ldrb r3, [r4, #5]
 *   0x082b37dc  str r3, [sp]
 *   0x082b37de  movs r2, #2
 *   0x082b37e0  movs r3, #5
 *   0x082b37e2  mov r1, r5
 *   0x082b37e4  mov r0, r7
 *   0x082b37e6  bl #0x82d31c8
 *   0x082b37ea  movs r3, #4
 *   0x082b37ec  b #0x82b37d6
 *   0x082b37ee  ldr.w r3, [r4, #0xe0]
 *   0x082b37f2  ldrb r3, [r3, #1]
 *   0x082b37f4  tst.w r3, #0x18
 *   0x082b37f8  beq #0x82b3800
 *   0x082b37fa  strb.w sb, [r5]
 *   0x082b37fe  b #0x82b3616
 *   0x082b3800  ldrb r2, [r4, #5]
 *   0x082b3802  ldrb r0, [r4, #4]
 *   0x082b3804  movs r1, #1
 *   0x082b3806  bl #0x829d5d4
 *   0x082b380a  cmp r0, #0
 *   0x082b380c  bne #0x82b37fa
 *   0x082b380e  b #0x82b366e
 *   0x082b3810  ldr.w r3, [r4, #0xe0]
 *   0x082b3814  ldrb r1, [r3]
 *   0x082b3816  cbnz r1, #0x82b3822
 *   0x082b3818  ldrb r3, [r4, #0xe]
 *   0x082b381a  lsls r3, r3, #0x1f
 *   0x082b381c  bmi #0x82b3822
 *   0x082b381e  ldrb r3, [r5, #1]
 *   0x082b3820  cbnz r3, #0x82b383e
 *   0x082b3822  mov r0, r4
 *   0x082b3824  bl #0x82b2f18
 *   0x082b3828  cmp r0, #0
 *   0x082b382a  beq.w #0x82b366e
 *   0x082b382e  ldr.w r3, [r4, #0xe0]
 *   0x082b3832  movs r2, #0
 *   0x082b3834  strb r2, [r3]
 *   0x082b3836  ldrb r3, [r4, #0xe]
 *   0x082b3838  bfi r3, r2, #0, #1
 *   0x082b383c  strb r3, [r4, #0xe]
 *   0x082b383e  ldr.w r3, [r4, #0xe0]
 *   0x082b3842  cbz r3, #0x82b3850
 *   0x082b3844  add.w r2, r4, #0xe0
 *   0x082b3848  movs r1, #1
 *   0x082b384a  mov r0, r4
 *   0x082b384c  bl #0x82b00cc
 *   0x082b3850  movs r0, #0
 *   0x082b3852  b #0x82b3670
 *   0x082b3854  ldr r1, [pc, #0x10]
 *   0x082b3856  ldr r0, [pc, #0x14]
 *   0x082b3858  movw r2, #0x41c
 *   0x082b385c  bl #0x8267dd4
 *   0x082b3860  b #0x82b3730
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d61e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b00aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b00cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0f0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082b3600(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b3600;
L082b3600:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242404u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0;
    r7 = r4 + 0x0000020Cu;
    r8 = 0x00000001u;
    r9 = 0x00000005u;
L082b3616:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b3854;
L082b361e:
    switch (r3) {
    case 0: goto L082b362e;
    case 1: goto L082b369a;
    case 2: goto L082b37ca;
    case 3: goto L082b37da;
    case 4: goto L082b37ee;
    case 5: goto L082b3810;
    default: return r0; }
L082b362e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b3676;
L082b3634:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 159));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b3676;
L082b363c:
    r5 = r4 + 0x00000190u;
    r0 = r5;
    r0 = ext_082af598(r0, r1, r2, r3);
    if (r0 != 0) goto L082b365e;
L082b3648:
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082af598(r0, r1, r2, r3);
    if (r0 != 0) goto L082b365e;
L082b3652:
    r1 = 0x0832FCB4u;
    r0 = 0x0832E881u;
    r2 = 0x0369u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b365e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d5d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b3850;
L082b366e:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b3670:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b3676:
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000000E0u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082b00aa(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b366e;
L082b3688:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = 0x00000038u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r8;
    goto L082b3616;
L082b369a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b372a;
L082b36a0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x2013u;
    r0 = r0 + 0x00000190u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r10 = r0;
    if (r0 == 0) goto L082b372a;
L082b36b2:
    r11 = r4 + 0x00000190u;
L082b36b6:
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_082d2bc8(r0, r1, r2, r3);
    if (r0 != 0) goto L082b371a;
L082b36c0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d61e(r0, r1, r2, r3);
    if (r0 == 0) goto L082b3720;
L082b36cc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = r3 + r10;
    r0 = r10;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 53)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 51)) = (uint16_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082b3616;
L082b371a:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b36b6;
L082b3720:
    r1 = r10;
    r0 = r11;
    r0 = ext_083090a0(r0, r1, r2, r3);
    goto L082b366e;
L082b372a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3734;
L082b3730:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3670;
L082b3734:
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000190u;
    r0 = ext_082d2bc8(r0, r1, r2, r3);
    r10 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3730;
L082b3744:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x2013u;
    r0 = r0 + 0x00000190u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L082b376c;
L082b3756:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r0 + 0x00000190u;
    r0 = ext_0830a0f0(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b3762:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = r10;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b3616;
L082b376c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r3 = r3 + r10;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = r1 + sh_lsr(r2, 1u);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r2);
    r3 = r3 & 0xFFFFu;
    if (r3 != 0) goto L082b37c0;
L082b3786:
    r3 = r1 ? (r2 / r1) : 0;
    r1 = r2 - r1 * r3;
    r1 = r1 & 0xFFFFu;
    if (r1 != 0) goto L082b37c4;
L082b3792:
    r0 = r3 & 0xFFFFu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b3796:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 3)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint16_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 150));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint16_t)r2;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3762;
L082b37c0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3796;
L082b37c4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    goto L082b3796;
L082b37ca:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b37d6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082b3730;
L082b37da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b37d6;
L082b37ee:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    _res = (r3 & 0x00000018u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3800;
L082b37fa:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r9;
    goto L082b3616;
L082b3800:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d5d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b37fa;
L082b380e:
    goto L082b366e;
L082b3810:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r1 != 0) goto L082b3822;
L082b3818:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b3822;
L082b381e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    if (r3 != 0) goto L082b383e;
L082b3822:
    r0 = r4;
    r0 = ext_082b2f18(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b366e;
L082b382e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
L082b383e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    if (r3 == 0) goto L082b3850;
L082b3844:
    r2 = r4 + 0x000000E0u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082b00cc(r0, r1, r2, r3);
L082b3850:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3670;
L082b3854:
    r1 = 0x0832FCB4u;
    r0 = 0x0832E881u;
    r2 = 0x041Cu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b3730;
    return r0;
}
