/*
 * func_082cfd14 — S865 CM4 image, flash 0x082CFD14, 750 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082cfd14  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082cfd18  ldr r3, [pc, #0x2e8]
 *   0x082cfd1a  ldr r5, [pc, #0x2ec]
 *   0x082cfd1c  ldr r7, [r3]
 *   0x082cfd1e  ldr r1, [pc, #0x2ec]
 *   0x082cfd20  ldrb r3, [r5]
 *   0x082cfd22  sub sp, #0x14
 *   0x082cfd24  movs r4, #0
 *   0x082cfd26  movs r2, #1
 *   0x082cfd28  mov r0, r4
 *   0x082cfd2a  strb.w r4, [sp, #0xf]
 *   0x082cfd2e  bl #0x81fd344
 *   0x082cfd32  ldrb r3, [r5]
 *   0x082cfd34  cmp r3, #6
 *   0x082cfd36  bhi.w #0x82cfff4
 *   0x082cfd3a  tbh [pc, r3, lsl #1]
 *   0x082cfd4c  mov.w r3, #-0x5e000000
 *   0x082cfd50  ldr r1, [pc, #0x2bc]
 *   0x082cfd52  ldr r3, [r3]
 *   0x082cfd54  ldr.w r8, [pc, #0x2fc]
 *   0x082cfd58  ldr r6, [pc, #0x2b8]
 *   0x082cfd5a  movs r2, #1
 *   0x082cfd5c  movs r0, #0
 *   0x082cfd5e  bl #0x81fd344
 *   0x082cfd62  movs r3, #1
 *   0x082cfd64  strb r3, [r5]
 *   0x082cfd66  ldr r3, [pc, #0x2b0]
 *   0x082cfd68  movs r5, #0
 *   0x082cfd6a  strh r5, [r3]
 *   0x082cfd6c  ldr r3, [pc, #0x2ac]
 *   0x082cfd6e  strb r5, [r3]
 *   0x082cfd70  bl #0x82c2dd0
 *   0x082cfd74  movs r2, #4
 *   0x082cfd76  mov r1, r5
 *   0x082cfd78  movs r0, #0xff
 *   0x082cfd7a  bl #0x829b564
 *   0x082cfd7e  strb.w r5, [r8]
 *   0x082cfd82  bl #0x82d4138
 *   0x082cfd86  bl #0x82cf7fc
 *   0x082cfd8a  mov.w r0, #-1
 *   0x082cfd8e  strb.w r5, [r6, #0x7fc]
 *   0x082cfd92  bl #0x829cf60
 *   0x082cfd96  mov r4, r6
 *   0x082cfd98  mov.w sb, #0x54
 *   0x082cfd9c  cmp r5, #5
 *   0x082cfd9e  bne #0x82cfe7a
 *   0x082cfda0  ldrb.w r3, [r4, #0x34c]
 *   0x082cfda4  lsls r6, r3, #0x1f
 *   0x082cfda6  bpl #0x82cfdb4
 *   0x082cfda8  movs r3, #2
 *   0x082cfdaa  movs r2, #4
 *   0x082cfdac  movs r1, #3
 *   0x082cfdae  movs r0, #0xff
 *   0x082cfdb0  bl #0x829b58a
 *   0x082cfdb4  ldrb.w r3, [r4, #0x3dc]
 *   0x082cfdb8  cbz r3, #0x82cfdc6
 *   0x082cfdba  movs r3, #2
 *   0x082cfdbc  movs r2, #5
 *   0x082cfdbe  movs r1, #3
 *   0x082cfdc0  movs r0, #0xff
 *   0x082cfdc2  bl #0x829b58a
 *   0x082cfdc6  ldr r3, [pc, #0x258]
 *   0x082cfdc8  ldr r0, [pc, #0x258]
 *   0x082cfdca  movs r5, #0
 *   0x082cfdcc  movs r2, #1
 *   0x082cfdce  strb r2, [r3]
 *   0x082cfdd0  mov r1, r5
 *   0x082cfdd2  movs r2, #0xc8
 *   0x082cfdd4  strh.w r5, [r4, #0x7f8]
 *   0x082cfdd8  str.w r5, [r4, #0x7ec]
 *   0x082cfddc  strb.w r5, [r8, #0x7d]
 *   0x082cfde0  bl #0x82665c0
 *   0x082cfde4  bl #0x8298a3c
 *   0x082cfde8  bl #0x8298868
 *   0x082cfdec  bl #0x82b2a7c
 *   0x082cfdf0  bl #0x82afc14
 *   0x082cfdf4  movs r2, #8
 *   0x082cfdf6  mov r1, r5
 *   0x082cfdf8  mov r0, r7
 *   0x082cfdfa  bl #0x82665c0
 *   0x082cfdfe  movs r2, #8
 *   0x082cfe00  mov r1, r5
 *   0x082cfe02  adds r0, r7, r2
 *   0x082cfe04  bl #0x82665c0
 *   0x082cfe08  ldrb.w r3, [r4, #0x34c]
 *   0x082cfe0c  ldr.w r0, [r4, #0x3c8]
 *   0x082cfe10  bfi r3, r5, #2, #1
 *   0x082cfe14  strb.w r3, [r4, #0x34c]
 *   0x082cfe18  cbz r0, #0x82cfe1e
 *   0x082cfe1a  bl #0x829cfe8
 *   0x082cfe1e  ldr.w r0, [r4, #0x3cc]
 *   0x082cfe22  cbz r0, #0x82cfe28
 *   0x082cfe24  bl #0x829cfe8
 *   0x082cfe28  ldrb.w r3, [r4, #0x520]
 *   0x082cfe2c  lsls r5, r3, #0x1f
 *   0x082cfe2e  bpl #0x82cfe46
 *   0x082cfe30  ldr r0, [pc, #0x1f4]
 *   0x082cfe32  bl #0x82b7a68
 *   0x082cfe36  ldr r0, [pc, #0x1f0]
 *   0x082cfe38  movs r2, #1
 *   0x082cfe3a  movs r1, #0
 *   0x082cfe3c  bl #0x829d23c
 *   0x082cfe40  movs r3, #5
 *   0x082cfe42  strb.w r3, [r4, #0x524]
 *   0x082cfe46  ldrb.w r3, [r4, #0x5fc]
 *   0x082cfe4a  lsls r0, r3, #0x1f
 *   0x082cfe4c  bpl #0x82cfe64
 *   0x082cfe4e  ldr r0, [pc, #0x1dc]
 *   0x082cfe50  bl #0x82b7a68
 *   0x082cfe54  ldr r0, [pc, #0x1d4]
 *   0x082cfe56  movs r2, #1
 *   0x082cfe58  movs r1, #0
 *   0x082cfe5a  bl #0x829d23c
 *   0x082cfe5e  movs r3, #5
 *   0x082cfe60  strb.w r3, [r4, #0x600]
 *   0x082cfe64  movs r3, #0
 *   0x082cfe66  strb.w r3, [r4, #0x508]
 *   0x082cfe6a  movs r2, #0x37
 *   0x082cfe6c  movs r3, #2
 *   0x082cfe6e  movs r1, #1
 *   0x082cfe70  movs r0, #0xff
 *   0x082cfe72  bl #0x829b58a
 *   0x082cfe76  movs r4, #4
 *   0x082cfe78  b #0x82cffd0
 *   0x082cfe7a  mla r3, sb, r5, r4
 *   0x082cfe7e  ldrb.w r3, [r3, #0xcc]
 *   0x082cfe82  lsls r3, r3, #0x1c
 *   0x082cfe84  bpl #0x82cfe8e
 *   0x082cfe86  ldrb.w r0, [r6, #0xcd]
 *   0x082cfe8a  bl #0x829cf84
 *   0x082cfe8e  adds r5, #1
 *   0x082cfe90  adds r6, #0x54
 *   0x082cfe92  b #0x82cfd9c
 *   0x082cfe94  movs r3, #3
 *   0x082cfe96  strb r3, [r5]
 *   0x082cfe98  ldr r4, [pc, #0x180]
 *   0x082cfe9a  ldrb r3, [r4]
 *   0x082cfe9c  cbnz r3, #0x82cfea8
 *   0x082cfe9e  add.w r0, sp, #0xf
 *   0x082cfea2  bl #0x82cfb90
 *   0x082cfea6  strb r0, [r4]
 *   0x082cfea8  ldrb.w r3, [sp, #0xf]
 *   0x082cfeac  cbz r3, #0x82cfee0
 *   0x082cfeae  ldrb r6, [r4]
 *   0x082cfeb0  cbnz r6, #0x82cfee0
 *   0x082cfeb2  ldr r7, [pc, #0x160]
 *   0x082cfeb4  mov.w sl, #0x78
 *   0x082cfeb8  mov sb, r7
 *   0x082cfeba  cmp r6, #2
 *   0x082cfebc  bne #0x82cff56
 *   0x082cfebe  movs r3, #0
 *   0x082cfec0  strh.w r3, [sb, #0x404]
 *   0x082cfec4  ldrb.w r3, [sb, #0x520]
 *   0x082cfec8  lsls r2, r3, #0x1f
 *   0x082cfeca  bpl #0x82cfed2
 *   0x082cfecc  ldr r0, [pc, #0x158]
 *   0x082cfece  bl #0x82b7930
 *   0x082cfed2  ldrb.w r3, [sb, #0x5fc]
 *   0x082cfed6  lsls r3, r3, #0x1f
 *   0x082cfed8  bpl #0x82cfee0
 *   0x082cfeda  ldr r0, [pc, #0x150]
 *   0x082cfedc  bl #0x82b7930
 *   0x082cfee0  ldrb r3, [r4]
 *   0x082cfee2  cbnz r3, #0x82cfeea
 *   0x082cfee4  bl #0x82cfc90
 *   0x082cfee8  strb r0, [r4]
 *   0x082cfeea  ldrb r6, [r4]
 *   0x082cfeec  ldrb.w r3, [sp, #0xf]
 *   0x082cfef0  orrs r6, r3
 *   0x082cfef2  mov.w r4, #4
 *   0x082cfef6  bne #0x82cffd0
 *   0x082cfef8  strb r4, [r5]
 *   0x082cfefa  ldr r0, [pc, #0x134]
 *   0x082cfefc  ldr r4, [pc, #0x134]
 *   0x082cfefe  bl #0x8309be0
 *   0x082cff02  ldr r0, [pc, #0x134]
 *   0x082cff04  bl #0x8309be0
 *   0x082cff08  bl #0x82d0058
 *   0x082cff0c  ldr r0, [r4, #0x38]
 *   0x082cff0e  cbz r0, #0x82cff28
 *   0x082cff10  bl #0x82d07a0
 *   0x082cff14  ldrb.w r3, [r4, #0x3c]
 *   0x082cff18  ldr r1, [pc, #0x120]
 *   0x082cff1a  str r6, [r4, #0x38]
 *   0x082cff1c  movs r2, #1
 *   0x082cff1e  mov r0, r6
 *   0x082cff20  bl #0x81fd344
 *   0x082cff24  strb.w r6, [r4, #0x3c]
 *   0x082cff28  movs r6, #0
 *   0x082cff2a  strb.w r6, [r4, #0x83]
 *   0x082cff2e  ldr r4, [pc, #0x110]
 *   0x082cff30  ldrb r3, [r4]
 *   0x082cff32  cmp r3, #1
 *   0x082cff34  bne #0x82cff4c
 *   0x082cff36  mov r2, r6
 *   0x082cff38  movs r1, #4
 *   0x082cff3a  movs r0, #0xff
 *   0x082cff3c  bl #0x829b564
 *   0x082cff40  cbz r0, #0x82cff4c
 *   0x082cff42  ldr r3, [pc, #0x100]
 *   0x082cff44  strb r6, [r4]
 *   0x082cff46  strb r6, [r3]
 *   0x082cff48  ldr r3, [pc, #0xfc]
 *   0x082cff4a  strb r6, [r3]
 *   0x082cff4c  movs r3, #5
 *   0x082cff4e  strb r3, [r5]
 *   0x082cff50  movs r2, #0x38
 *   0x082cff52  movs r3, #2
 *   0x082cff54  b #0x82cfe6e
 *   0x082cff56  mla r3, sl, r6, sb
 *   0x082cff5a  ldrb.w r3, [r3, #0x418]
 *   0x082cff5e  lsls r1, r3, #0x1f
 *   0x082cff60  bpl #0x82cff9e
 *   0x082cff62  movs r2, #2
 *   0x082cff64  mov r1, r2
 *   0x082cff66  movs r0, #0xff
 *   0x082cff68  bl #0x829b5b2
 *   0x082cff6c  add.w fp, r7, #0x418
 *   0x082cff70  mov r3, r0
 *   0x082cff72  cmp r0, #0
 *   0x082cff74  beq #0x82cfebe
 *   0x082cff76  addw r1, r7, #0x424
 *   0x082cff7a  mov.w r8, #5
 *   0x082cff7e  add.w r8, r8, #-1
 *   0x082cff82  ands r8, r8, #0xff
 *   0x082cff86  beq #0x82cff8e
 *   0x082cff88  ldrb.w r2, [r7, #0x41c]
 *   0x082cff8c  cbnz r2, #0x82cffa4
 *   0x082cff8e  mov r0, r3
 *   0x082cff90  ldrb.w r1, [r7, #0x41b]
 *   0x082cff94  bl #0x829d17c
 *   0x082cff98  mov r0, fp
 *   0x082cff9a  bl #0x82b5b6c
 *   0x082cff9e  adds r6, #1
 *   0x082cffa0  adds r7, #0x78
 *   0x082cffa2  b #0x82cfeba
 *   0x082cffa4  ldr r0, [r1], #4
 *   0x082cffa8  cmp r0, #0
 *   0x082cffaa  beq #0x82cff7e
 *   0x082cffac  strd r3, r1, [sp]
 *   0x082cffb0  bl #0x82d0448
 *   0x082cffb4  ldrb.w r2, [sp, #0xf]
 *   0x082cffb8  subs r2, #1
 *   0x082cffba  ldrd r3, r1, [sp]
 *   0x082cffbe  strb.w r2, [sp, #0xf]
 *   0x082cffc2  b #0x82cff7e
 *   0x082cffc4  bl #0x82cf430
 *   0x082cffc8  strb r4, [r5]
 *   0x082cffca  bl #0x82abcfc
 *   0x082cffce  movs r4, #0
 *   0x082cffd0  ldr r2, [pc, #0x44]
 *   0x082cffd2  ldrh r3, [r2]
 *   0x082cffd4  adds r3, #1
 *   0x082cffd6  uxth r3, r3
 *   0x082cffd8  cmp.w r3, #0x3e8
 *   0x082cffdc  strh r3, [r2]
 *   0x082cffde  bls #0x82cffec
 *   0x082cffe0  ldr r1, [pc, #0x68]
 *   0x082cffe2  ldr r0, [pc, #0x6c]
 *   0x082cffe4  movw r2, #0x614
 *   0x082cffe8  bl #0x8267dd4
 *   0x082cffec  mov r0, r4
 *   0x082cffee  add sp, #0x14
 *   0x082cfff0  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082cfff4  ldr r1, [pc, #0x54]
 *   0x082cfff6  ldr r0, [pc, #0x58]
 *   0x082cfff8  movw r2, #0x60c
 *   0x082cfffc  bl #0x8267dd4
 *   0x082d0000  b #0x82cfe76
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298a3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b58a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829cf60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829cf84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829cfe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d17c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d23c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abcfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afc14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2a7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7930(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7a68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c2dd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cfb90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cfc90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0058(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d07a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309be0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082cfd14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cfd14;
L082cfd14:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14242400u;
    r5 = 0x14242F67u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x060CABA7u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cfff4;
L082cfd3a:
    switch (r3) {
    case 0: goto L082cfd4c;
    case 1: goto L082cfe76;
    case 2: goto L082cfe94;
    case 3: goto L082cfe98;
    case 4: goto L082cfff4;
    case 5: goto L082cfe76;
    case 6: goto L082cffc4;
    default: return r0; }
L082cfd4c:
    r3 = 0xA2000000u;
    r1 = 0x060CABD5u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r8 = 0x142422A4u;
    r6 = 0x14242404u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = 0x14242F68u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r5;
    r3 = 0x14242F6Au;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r5;
    r0 = ext_082c2dd0(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b564(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r5;
    r0 = ext_082d4138(r0, r1, r2, r3);
    r0 = ext_082cf7fc(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2044)) = (uint8_t)r5;
    r0 = ext_0829cf60(r0, r1, r2, r3);
    r4 = r6;
    r9 = 0x00000054u;
L082cfd9c:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cfe7a;
L082cfda0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 844));
    r6 = sh_lsl(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cfdb4;
L082cfda8:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b58a(r0, r1, r2, r3);
L082cfdb4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 988));
    if (r3 == 0) goto L082cfdc6;
L082cfdba:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b58a(r0, r1, r2, r3);
L082cfdc6:
    r3 = 0x142087B9u;
    r0 = 0x14242B28u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r1 = r5;
    r2 = 0x000000C8u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2040)) = (uint16_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2028)) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 125)) = (uint8_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_08298a3c(r0, r1, r2, r3);
    r0 = ext_08298868(r0, r1, r2, r3);
    r0 = ext_082b2a7c(r0, r1, r2, r3);
    r0 = ext_082afc14(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 844));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 968));
    r3 = (r3 & ~0x00000004u) | ((r5 << 2) & 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 844)) = (uint8_t)r3;
    if (r0 == 0) goto L082cfe1e;
L082cfe1a:
    r0 = ext_0829cfe8(r0, r1, r2, r3);
L082cfe1e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 972));
    if (r0 == 0) goto L082cfe28;
L082cfe24:
    r0 = ext_0829cfe8(r0, r1, r2, r3);
L082cfe28:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1312));
    r5 = sh_lsl(r3, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cfe46;
L082cfe30:
    r0 = 0x14242924u;
    r0 = ext_082b7a68(r0, r1, r2, r3);
    r0 = 0x14242924u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d23c(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1316)) = (uint8_t)r3;
L082cfe46:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1532));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cfe64;
L082cfe4e:
    r0 = 0x14242A00u;
    r0 = ext_082b7a68(r0, r1, r2, r3);
    r0 = 0x14242A00u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d23c(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1536)) = (uint8_t)r3;
L082cfe64:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1288)) = (uint8_t)r3;
    r2 = 0x00000037u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cfe6e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b58a(r0, r1, r2, r3);
L082cfe76:
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cffd0;
L082cfe7a:
    r3 = r9 * r5 + r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 204));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cfe8e;
L082cfe86:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 205));
    r0 = ext_0829cf84(r0, r1, r2, r3);
L082cfe8e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000054u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000054u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082cfd9c;
L082cfe94:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082cfe98:
    r4 = 0x14242F6Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L082cfea8;
L082cfe9e:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Fu;
    r0 = ext_082cfb90(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
L082cfea8:
    r3 = *(volatile uint8_t *)((_frame + 983));
    if (r3 == 0) goto L082cfee0;
L082cfeae:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r6 != 0) goto L082cfee0;
L082cfeb2:
    r7 = 0x14242404u;
    r10 = 0x00000078u;
    r9 = r7;
L082cfeba:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cff56;
L082cfebe:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 1028)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1312));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cfed2;
L082cfecc:
    r0 = 0x14242924u;
    r0 = ext_082b7930(r0, r1, r2, r3);
L082cfed2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1532));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cfee0;
L082cfeda:
    r0 = 0x14242A00u;
    r0 = ext_082b7930(r0, r1, r2, r3);
L082cfee0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L082cfeea;
L082cfee4:
    r0 = ext_082cfc90(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
L082cfeea:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)((_frame + 983));
    r6 = (r6 | r3);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000004u;
    if (!fZ) goto L082cffd0;
L082cfef8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    r0 = 0x14244B4Cu;
    r4 = 0x14242DCCu;
    r0 = ext_08309be0(r0, r1, r2, r3);
    r0 = 0x14244B40u;
    r0 = ext_08309be0(r0, r1, r2, r3);
    r0 = ext_082d0058(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    if (r0 == 0) goto L082cff28;
L082cff10:
    r0 = ext_082d07a0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r1 = 0x060CAC08u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_081fd344(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r6;
L082cff28:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 131)) = (uint8_t)r6;
    r4 = 0x142423EDu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cff4c;
L082cff36:
    r2 = r6;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b564(r0, r1, r2, r3);
    if (r0 == 0) goto L082cff4c;
L082cff42:
    r3 = 0x142423ECu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r6;
    r3 = 0x142423EBu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r6;
L082cff4c:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r2 = 0x00000038u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cfe6e;
L082cff56:
    r3 = r10 * r6 + r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1048));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082cff9e;
L082cff62:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    r11 = r7 + 0x00000418u;
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cfebe;
L082cff76:
    r1 = r7 + 0x00000424u;
    r8 = 0x00000005u;
L082cff7e:
    r8 = r8 + 0xFFFFFFFFu;
    r8 = (r8 & 0x000000FFu);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cff8e;
L082cff88:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1052));
    if (r2 != 0) goto L082cffa4;
L082cff8e:
    r0 = r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1051));
    r0 = ext_0829d17c(r0, r1, r2, r3);
    r0 = r11;
    r0 = ext_082b5b6c(r0, r1, r2, r3);
L082cff9e:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000078u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000078u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082cfeba;
L082cffa4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 4;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cff7e;
L082cffac:
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r1;
    r0 = ext_082d0448(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 983));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4);
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r2;
    goto L082cff7e;
L082cffc4:
    r0 = ext_082cf430(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    r0 = ext_082abcfc(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cffd0:
    r2 = 0x14242F68u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000003E8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    if ((!fC || fZ)) goto L082cffec;
L082cffe0:
    r1 = 0x0833069Cu;
    r0 = 0x0832E881u;
    r2 = 0x0614u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cffec:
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
L082cfff4:
    r1 = 0x0833069Cu;
    r0 = 0x0832E881u;
    r2 = 0x060Cu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082cfe76;
    return r0;
}
