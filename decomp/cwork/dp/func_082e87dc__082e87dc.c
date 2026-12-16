/*
 * func_082e87dc — S865 CM4 image, flash 0x082E87DC, 650 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082e87dc  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e87e0  sub sp, #0x54
 *   0x082e87e2  ldr r6, [sp, #0x8c]
 *   0x082e87e4  ldrsh.w r4, [sp, #0x80]
 *   0x082e87e8  str r3, [sp, #0x18]
 *   0x082e87ea  str r6, [sp, #0x4c]
 *   0x082e87ec  ldr r3, [sp, #0x78]
 *   0x082e87ee  ldr r6, [sp, #0x90]
 *   0x082e87f0  str r4, [sp, #8]
 *   0x082e87f2  str r3, [sp, #0x24]
 *   0x082e87f4  str r6, [sp, #0xc]
 *   0x082e87f6  ldrsh.w r3, [sp, #0x7c]
 *   0x082e87fa  ldr r6, [sp, #8]
 *   0x082e87fc  str r0, [sp, #0x10]
 *   0x082e87fe  orrs r6, r3
 *   0x082e8800  str r1, [sp, #4]
 *   0x082e8802  ldrd r5, r4, [sp, #0x84]
 *   0x082e8806  bne #0x82e881c
 *   0x082e8808  cmp r1, r0
 *   0x082e880a  beq.w #0x82e8a60
 *   0x082e880e  ldr r3, [sp, #0x24]
 *   0x082e8810  lsls r2, r3, #2
 *   0x082e8812  add sp, #0x54
 *   0x082e8814  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e8818  b.w #0x83056c4
 *   0x082e881c  movs r0, #6
 *   0x082e881e  mul r1, r0, r5
 *   0x082e8822  ldr r6, [pc, #0x244]
 *   0x082e8824  muls r0, r4, r0
 *   0x082e8826  add.w lr, r6, r1
 *   0x082e882a  ldrh.w ip, [r6, r1]
 *   0x082e882e  mov.w r1, #0x4000
 *   0x082e8832  smlabb ip, r3, ip, r1
 *   0x082e8836  sbfx r7, ip, #0xf, #0x10
 *   0x082e883a  ldrh.w ip, [lr, #2]
 *   0x082e883e  str r7, [sp, #0x40]
 *   0x082e8840  smlabb ip, r3, ip, r1
 *   0x082e8844  sbfx r7, ip, #0xf, #0x10
 *   0x082e8848  ldrh.w ip, [lr, #4]
 *   0x082e884c  str r7, [sp, #0x44]
 *   0x082e884e  smlabb ip, r3, ip, r1
 *   0x082e8852  sbfx r7, ip, #0xf, #0x10
 *   0x082e8856  add.w ip, r6, r0
 *   0x082e885a  ldrh r0, [r6, r0]
 *   0x082e885c  ldr r6, [sp, #8]
 *   0x082e885e  str r7, [sp, #0x48]
 *   0x082e8860  smlabb r0, r6, r0, r1
 *   0x082e8864  sbfx r0, r0, #0xf, #0x10
 *   0x082e8868  str r0, [sp, #0x30]
 *   0x082e886a  ldrh.w r0, [ip, #2]
 *   0x082e886e  smlabb r0, r6, r0, r1
 *   0x082e8872  sbfx r0, r0, #0xf, #0x10
 *   0x082e8876  str r0, [sp, #0x34]
 *   0x082e8878  ldrh.w r0, [ip, #4]
 *   0x082e887c  smlabb r1, r6, r0, r1
 *   0x082e8880  mvn r0, #3
 *   0x082e8884  sbfx r1, r1, #0xf, #0x10
 *   0x082e8888  str r1, [sp, #0x38]
 *   0x082e888a  ldr r1, [sp, #0x18]
 *   0x082e888c  muls r0, r1, r0
 *   0x082e888e  ldr r1, [sp, #4]
 *   0x082e8890  add r1, r0
 *   0x082e8892  ldr r6, [r1, #4]
 *   0x082e8894  ldr sl, [r1, #-0x8]
 *   0x082e8898  str r6, [sp, #0x1c]
 *   0x082e889a  ldr r6, [sp, #4]
 *   0x082e889c  ldr r0, [r6, r0]
 *   0x082e889e  str r0, [sp, #0x14]
 *   0x082e88a0  ldr r0, [r1, #-0x4]
 *   0x082e88a4  ldr r1, [sp, #8]
 *   0x082e88a6  str r0, [sp, #0x20]
 *   0x082e88a8  cmp r3, r1
 *   0x082e88aa  bne #0x82e88b2
 *   0x082e88ac  ldr r3, [sp, #0x18]
 *   0x082e88ae  cmp r3, r2
 *   0x082e88b0  beq #0x82e8902
 *   0x082e88b2  ldr r3, [sp, #0x18]
 *   0x082e88b4  ldr r1, [sp, #4]
 *   0x082e88b6  rsb.w r3, r3, #0x40000000
 *   0x082e88ba  adds r3, #1
 *   0x082e88bc  add.w r3, r1, r3, lsl #2
 *   0x082e88c0  str r3, [sp, #0x2c]
 *   0x082e88c2  mvn r3, #3
 *   0x082e88c6  mla r2, r3, r2, r1
 *   0x082e88ca  movs r1, #0
 *   0x082e88cc  ldr r3, [sp, #0xc]
 *   0x082e88ce  cmp r1, r3
 *   0x082e88d0  blt #0x82e890c
 *   0x082e88d2  bic.w r0, r3, r3, asr #31
 *   0x082e88d6  ldr r3, [sp, #8]
 *   0x082e88d8  cmp r3, #0
 *   0x082e88da  bne.w #0x82e8a38
 *   0x082e88de  ldr r3, [sp, #0x10]
 *   0x082e88e0  ldr r2, [sp, #4]
 *   0x082e88e2  cmp r2, r3
 *   0x082e88e4  beq.w #0x82e8a60
 *   0x082e88e8  ldr r3, [sp, #0x24]
 *   0x082e88ea  ldr r2, [sp, #0xc]
 *   0x082e88ec  ldr r1, [sp, #4]
 *   0x082e88ee  subs r2, r3, r2
 *   0x082e88f0  ldr r3, [sp, #0xc]
 *   0x082e88f2  lsls r2, r2, #2
 *   0x082e88f4  add.w r1, r1, r3, lsl #2
 *   0x082e88f8  ldrd r0, r3, [sp, #0xc]
 *   0x082e88fc  add.w r0, r3, r0, lsl #2
 *   0x082e8900  b #0x82e8812
 *   0x082e8902  cmp r5, r4
 *   0x082e8904  bne #0x82e88b2
 *   0x082e8906  movs r0, #0
 *   0x082e8908  str r0, [sp, #0xc]
 *   0x082e890a  b #0x82e88d6
 *   0x082e890c  ldr r3, [sp, #0x2c]
 *   0x082e890e  movw r4, #0x7fff
 *   0x082e8912  mov r0, r3
 *   0x082e8914  ldr r3, [r0, #4]!
 *   0x082e8918  ldr.w r8, [r2]
 *   0x082e891c  str r3, [sp, #0x3c]
 *   0x082e891e  ldr r3, [sp, #0x4c]
 *   0x082e8920  str r0, [sp, #0x2c]
 *   0x082e8922  ldrsh.w r3, [r3, r1, lsl #1]
 *   0x082e8926  asr.w fp, r8, #0x10
 *   0x082e892a  muls r3, r3, r3
 *   0x082e892c  sbfx r0, r3, #0xf, #0x10
 *   0x082e8930  sub.w r3, r4, r3, asr #15
 *   0x082e8934  ldr r4, [sp, #0x40]
 *   0x082e8936  sxth r3, r3
 *   0x082e8938  mul r6, r3, r4
 *   0x082e893c  ldr r4, [sp, #0x44]
 *   0x082e893e  sbfx r6, r6, #0xf, #0x10
 *   0x082e8942  mul r5, r3, r4
 *   0x082e8946  ldr r4, [r2, #4]!
 *   0x082e894a  uxth.w r8, r8
 *   0x082e894e  ldr r7, [r2, #-0x8]
 *   0x082e8952  mul r8, r6, r8
 *   0x082e8956  add.w ip, r4, r7
 *   0x082e895a  ldr r4, [sp, #0x48]
 *   0x082e895c  ldr r7, [r2, #-0xc]
 *   0x082e8960  muls r3, r4, r3
 *   0x082e8962  ldr r4, [r2, #4]
 *   0x082e8964  mul fp, r6, fp
 *   0x082e8968  add.w sb, r4, r7
 *   0x082e896c  ldr r7, [sp, #0x34]
 *   0x082e896e  ldr r6, [sp, #4]
 *   0x082e8970  mul lr, r0, r7
 *   0x082e8974  sbfx r7, lr, #0xf, #0x10
 *   0x082e8978  str r7, [sp, #0x28]
 *   0x082e897a  ldr r7, [sp, #0x1c]
 *   0x082e897c  ldr.w r6, [r6, r1, lsl #2]
 *   0x082e8980  mov lr, r7
 *   0x082e8982  asr.w r8, r8, #0xf
 *   0x082e8986  add.w fp, r8, fp, lsl #1
 *   0x082e898a  sbfx r5, r5, #0xf, #0x10
 *   0x082e898e  add fp, r6
 *   0x082e8990  asr.w r6, ip, #0x10
 *   0x082e8994  uxth.w ip, ip
 *   0x082e8998  sbfx r3, r3, #0xf, #0x10
 *   0x082e899c  muls r6, r5, r6
 *   0x082e899e  mul ip, r5, ip
 *   0x082e89a2  asr.w r5, sb, #0x10
 *   0x082e89a6  uxth.w sb, sb
 *   0x082e89aa  mul sb, r3, sb
 *   0x082e89ae  muls r5, r3, r5
 *   0x082e89b0  ldr r4, [sp, #0x30]
 *   0x082e89b2  asr.w ip, ip, #0xf
 *   0x082e89b6  muls r4, r0, r4
 *   0x082e89b8  add.w ip, ip, r6, lsl #1
 *   0x082e89bc  asr.w sb, sb, #0xf
 *   0x082e89c0  ldr r3, [sp, #0x14]
 *   0x082e89c2  add.w r5, sb, r5, lsl #1
 *   0x082e89c6  add fp, ip
 *   0x082e89c8  add fp, r5
 *   0x082e89ca  ldrh.w r5, [sp, #0x14]
 *   0x082e89ce  sbfx r4, r4, #0xf, #0x10
 *   0x082e89d2  asrs r3, r3, #0x10
 *   0x082e89d4  muls r3, r4, r3
 *   0x082e89d6  muls r4, r5, r4
 *   0x082e89d8  ldr r7, [sp, #0x20]
 *   0x082e89da  asrs r4, r4, #0xf
 *   0x082e89dc  add.w r4, r4, r3, lsl #1
 *   0x082e89e0  add lr, r7
 *   0x082e89e2  add fp, r4
 *   0x082e89e4  ldr r4, [sp, #0x28]
 *   0x082e89e6  ldr r7, [sp, #0x38]
 *   0x082e89e8  asr.w r3, lr, #0x10
 *   0x082e89ec  uxth.w lr, lr
 *   0x082e89f0  mul lr, r4, lr
 *   0x082e89f4  muls r0, r7, r0
 *   0x082e89f6  muls r3, r4, r3
 *   0x082e89f8  ldr r7, [sp, #0x3c]
 *   0x082e89fa  asr.w lr, lr, #0xf
 *   0x082e89fe  add sl, r7
 *   0x082e8a00  sbfx r0, r0, #0xf, #0x10
 *   0x082e8a04  add.w lr, lr, r3, lsl #1
 *   0x082e8a08  asr.w r3, sl, #0x10
 *   0x082e8a0c  uxth.w sl, sl
 *   0x082e8a10  muls r3, r0, r3
 *   0x082e8a12  mul r0, r0, sl
 *   0x082e8a16  asrs r0, r0, #0xf
 *   0x082e8a18  add.w r0, r0, r3, lsl #1
 *   0x082e8a1c  add fp, lr
 *   0x082e8a1e  ldr r3, [sp, #0x10]
 *   0x082e8a20  add r0, fp
 *   0x082e8a22  str.w r0, [r3, r1, lsl #2]
 *   0x082e8a26  ldr r3, [sp, #0x14]
 *   0x082e8a28  ldr.w sl, [sp, #0x20]
 *   0x082e8a2c  str r3, [sp, #0x20]
 *   0x082e8a2e  ldr r3, [sp, #0x1c]
 *   0x082e8a30  adds r1, #1
 *   0x082e8a32  str r3, [sp, #0x14]
 *   0x082e8a34  str r7, [sp, #0x1c]
 *   0x082e8a36  b #0x82e88cc
 *   0x082e8a38  ldr r3, [sp, #0x38]
 *   0x082e8a3a  ldr r1, [sp, #4]
 *   0x082e8a3c  str r3, [sp, #0x80]
 *   0x082e8a3e  ldr r3, [sp, #0x34]
 *   0x082e8a40  ldr r4, [sp, #0x10]
 *   0x082e8a42  str r3, [sp, #0x7c]
 *   0x082e8a44  ldr r3, [sp, #0x30]
 *   0x082e8a46  ldr r2, [sp, #0x18]
 *   0x082e8a48  str r3, [sp, #0x78]
 *   0x082e8a4a  ldr r3, [sp, #0x24]
 *   0x082e8a4c  add.w r1, r1, r0, lsl #2
 *   0x082e8a50  subs r3, r3, r0
 *   0x082e8a52  add.w r0, r4, r0, lsl #2
 *   0x082e8a56  add sp, #0x54
 *   0x082e8a58  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e8a5c  b.w #0x82e8500
 *   0x082e8a60  add sp, #0x54
 *   0x082e8a62  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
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
uint32_t func_082e87dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082e87dc;
L082e87dc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint32_t *)((_frame + 1044));
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 1032)));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r6 = *(volatile uint32_t *)((_frame + 1048));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r6;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 1028)));
    r6 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r0;
    r6 = (r6 | r3);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r1;
    r5 = *(volatile uint32_t *)((_frame + 1036));
    r4 = *(volatile uint32_t *)((uint8_t *)((_frame + 1036)) + 4);
    if (!fZ) goto L082e881c;
L082e8808:
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e8a60;
L082e880e:
    r3 = *(volatile uint32_t *)((_frame + 940));
    r2 = sh_lsl(r3, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082e8812:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082e881c:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 * r5;
    r6 = 0x0833189Cu;
    r0 = r4 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r6 + r1;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r1));
    r1 = 0x00004000u;
    r12 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r12 & 0xFFFFu) + (int32_t)r1);
    r7 = (uint32_t)((int32_t)(r12 << 1) >> 16);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + 2));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r7;
    r12 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r12 & 0xFFFFu) + (int32_t)r1);
    r7 = (uint32_t)((int32_t)(r12 << 1) >> 16);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + 4));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r7;
    r12 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r12 & 0xFFFFu) + (int32_t)r1);
    r7 = (uint32_t)((int32_t)(r12 << 1) >> 16);
    r12 = r6 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    r6 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r7;
    r0 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r1);
    r0 = (uint32_t)((int32_t)(r0 << 1) >> 16);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    r0 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r1);
    r0 = (uint32_t)((int32_t)(r0 << 1) >> 16);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    r1 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r1);
    r0 = ~0x00000003u;
    r1 = (uint32_t)((int32_t)(r1 << 1) >> 16);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 928));
    r0 = r1 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 908));
    r1 = r1 + r0;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 908));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r1 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e88b2;
L082e88ac:
    r3 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e8902;
L082e88b2:
    r3 = *(volatile uint32_t *)((_frame + 928));
    r1 = *(volatile uint32_t *)((_frame + 908));
    r3 = 0x40000000u - r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = ~0x00000003u;
    r2 = r3 * r2 + r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e88cc:
    r3 = *(volatile uint32_t *)((_frame + 916));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082e890c;
L082e88d2:
    r0 = (r3 & ~sh_asr(r3, 31u));
L082e88d6:
    r3 = *(volatile uint32_t *)((_frame + 912));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e8a38;
L082e88de:
    r3 = *(volatile uint32_t *)((_frame + 920));
    r2 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e8a60;
L082e88e8:
    r3 = *(volatile uint32_t *)((_frame + 940));
    r2 = *(volatile uint32_t *)((_frame + 916));
    r1 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)((_frame + 916));
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 + sh_lsl(r3, 2u);
    r0 = *(volatile uint32_t *)((_frame + 916));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4);
    r0 = r3 + sh_lsl(r0, 2u);
    goto L082e8812;
L082e8902:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e88b2;
L082e8906:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r0;
    goto L082e88d6;
L082e890c:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r4 = 0x7FFFu;
    r0 = r3;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r0 = (uint32_t)_ea;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + (r1 << 1))));
    r11 = (uint32_t)((int32_t)r8 >> (0x00000010u & 0xFFu));
    r3 = r3 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)((int32_t)(r3 << 1) >> 16);
    r3 = r4 - sh_asr(r3, 15u);
    r4 = *(volatile uint32_t *)((_frame + 968));
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    r6 = r3 * r4;
    r4 = *(volatile uint32_t *)((_frame + 972));
    r6 = (uint32_t)((int32_t)(r6 << 1) >> 16);
    r5 = r3 * r4;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 4));
    r4 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    r8 = r8 & 0xFFFFu;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r8 = r6 * r8;
    r12 = r4 + r7;
    r4 = *(volatile uint32_t *)((_frame + 976));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r11 = r6 * r11;
    r9 = r4 + r7;
    r7 = *(volatile uint32_t *)((_frame + 956));
    r6 = *(volatile uint32_t *)((_frame + 908));
    lr_ = r0 * r7;
    r7 = (uint32_t)((int32_t)(lr_ << 1) >> 16);
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)((_frame + 932));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r1 << 2)));
    lr_ = r7;
    r8 = (uint32_t)((int32_t)r8 >> (0x0000000Fu & 0xFFu));
    r11 = r8 + sh_lsl(r11, 1u);
    r5 = (uint32_t)((int32_t)(r5 << 1) >> 16);
    r11 = r11 + r6;
    r6 = (uint32_t)((int32_t)r12 >> (0x00000010u & 0xFFu));
    r12 = r12 & 0xFFFFu;
    r3 = (uint32_t)((int32_t)(r3 << 1) >> 16);
    r6 = r5 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r5 * r12;
    r5 = (uint32_t)((int32_t)r9 >> (0x00000010u & 0xFFu));
    r9 = r9 & 0xFFFFu;
    r9 = r3 * r9;
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)((_frame + 952));
    r12 = (uint32_t)((int32_t)r12 >> (0x0000000Fu & 0xFFu));
    r4 = r0 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r12 + sh_lsl(r6, 1u);
    r9 = (uint32_t)((int32_t)r9 >> (0x0000000Fu & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 924));
    r5 = r9 + sh_lsl(r5, 1u);
    r11 = r11 + r12;
    r11 = r11 + r5;
    r5 = *(volatile uint16_t *)((_frame + 924));
    r4 = (uint32_t)((int32_t)(r4 << 1) >> 16);
    r3 = sh_asr(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r5 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)((_frame + 936));
    r4 = sh_asr(r4, 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r4 + sh_lsl(r3, 1u);
    lr_ = lr_ + r7;
    r11 = r11 + r4;
    r4 = *(volatile uint32_t *)((_frame + 944));
    r7 = *(volatile uint32_t *)((_frame + 960));
    r3 = (uint32_t)((int32_t)lr_ >> (0x00000010u & 0xFFu));
    lr_ = lr_ & 0xFFFFu;
    lr_ = r4 * lr_;
    r0 = r7 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)((_frame + 964));
    lr_ = (uint32_t)((int32_t)lr_ >> (0x0000000Fu & 0xFFu));
    r10 = r10 + r7;
    r0 = (uint32_t)((int32_t)(r0 << 1) >> 16);
    lr_ = lr_ + sh_lsl(r3, 1u);
    r3 = (uint32_t)((int32_t)r10 >> (0x00000010u & 0xFFu));
    r10 = r10 & 0xFFFFu;
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 * r10;
    r0 = sh_asr(r0, 0x0000000Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 + sh_lsl(r3, 1u);
    r11 = r11 + lr_;
    r3 = *(volatile uint32_t *)((_frame + 920));
    r0 = r0 + r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r1 << 2))) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)((_frame + 924));
    r10 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 932));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r7;
    goto L082e88cc;
L082e8a38:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)((_frame + 908));
    *(volatile uint32_t *)((_frame + 1032)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r4 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 952));
    r2 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 940));
    r1 = r1 + sh_lsl(r0, 2u);
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r4 + sh_lsl(r0, 2u);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082e8a60:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
