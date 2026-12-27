/*
 * func_081caea8 — S865 CM4 image, flash 0x081CAEA8, 706 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081caea8  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x081caeac  ldr r5, [sp, #0x20]
 *   0x081caeae  mov r4, r0
 *   0x081caeb0  mov ip, r1
 *   0x081caeb2  cmp r3, #0
 *   0x081caeb4  bne.w #0x81cafbe
 *   0x081caeb8  cmp r2, r1
 *   0x081caeba  mov r7, r2
 *   0x081caebc  bls #0x81caf4e
 *   0x081caebe  clz r2, r2
 *   0x081caec2  cbz r2, #0x81caed6
 *   0x081caec4  rsb.w r0, r2, #0x20
 *   0x081caec8  lsr.w r0, r4, r0
 *   0x081caecc  lsls r1, r2
 *   0x081caece  lsls r7, r2
 *   0x081caed0  orr.w ip, r0, r1
 *   0x081caed4  lsls r4, r2
 *   0x081caed6  lsr.w r8, r7, #0x10
 *   0x081caeda  lsrs r3, r4, #0x10
 *   0x081caedc  udiv r6, ip, r8
 *   0x081caee0  uxth.w lr, r7
 *   0x081caee4  mls r1, r8, r6, ip
 *   0x081caee8  orr.w r3, r3, r1, lsl #16
 *   0x081caeec  mul r1, r6, lr
 *   0x081caef0  cmp r1, r3
 *   0x081caef2  bls #0x81caf08
 *   0x081caef4  adds r3, r7, r3
 *   0x081caef6  add.w r0, r6, #-1
 *   0x081caefa  bhs.w #0x81cb130
 *   0x081caefe  cmp r1, r3
 *   0x081caf00  bls.w #0x81cb130
 *   0x081caf04  subs r6, #2
 *   0x081caf06  add r3, r7
 *   0x081caf08  subs r3, r3, r1
 *   0x081caf0a  uxth r4, r4
 *   0x081caf0c  udiv r0, r3, r8
 *   0x081caf10  mls r3, r8, r0, r3
 *   0x081caf14  orr.w r4, r4, r3, lsl #16
 *   0x081caf18  mul lr, r0, lr
 *   0x081caf1c  cmp lr, r4
 *   0x081caf1e  bls #0x81caf34
 *   0x081caf20  adds r4, r7, r4
 *   0x081caf22  add.w r3, r0, #-1
 *   0x081caf26  bhs.w #0x81cb134
 *   0x081caf2a  cmp lr, r4
 *   0x081caf2c  bls.w #0x81cb134
 *   0x081caf30  subs r0, #2
 *   0x081caf32  add r4, r7
 *   0x081caf34  orr.w r0, r0, r6, lsl #16
 *   0x081caf38  sub.w r4, r4, lr
 *   0x081caf3c  movs r6, #0
 *   0x081caf3e  cbz r5, #0x81caf48
 *   0x081caf40  lsrs r4, r2
 *   0x081caf42  movs r3, #0
 *   0x081caf44  strd r4, r3, [r5]
 *   0x081caf48  mov r1, r6
 *   0x081caf4a  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081caf4e  cbnz r2, #0x81caf52
 *   0x081caf50  udf #0xff
 *   0x081caf52  clz r2, r2
 *   0x081caf56  cmp r2, #0
 *   0x081caf58  bne #0x81caffc
 *   0x081caf5a  subs r3, r1, r7
 *   0x081caf5c  lsr.w lr, r7, #0x10
 *   0x081caf60  uxth.w r8, r7
 *   0x081caf64  movs r6, #1
 *   0x081caf66  udiv ip, r3, lr
 *   0x081caf6a  lsrs r1, r4, #0x10
 *   0x081caf6c  mls r3, lr, ip, r3
 *   0x081caf70  orr.w r1, r1, r3, lsl #16
 *   0x081caf74  mul r3, r8, ip
 *   0x081caf78  cmp r3, r1
 *   0x081caf7a  bls #0x81caf8c
 *   0x081caf7c  adds r1, r7, r1
 *   0x081caf7e  add.w r0, ip, #-1
 *   0x081caf82  bhs #0x81caf8a
 *   0x081caf84  cmp r3, r1
 *   0x081caf86  bhi.w #0x81cb15c
 *   0x081caf8a  mov ip, r0
 *   0x081caf8c  subs r1, r1, r3
 *   0x081caf8e  uxth r3, r4
 *   0x081caf90  udiv r0, r1, lr
 *   0x081caf94  mls r1, lr, r0, r1
 *   0x081caf98  orr.w r4, r3, r1, lsl #16
 *   0x081caf9c  mul r8, r8, r0
 *   0x081cafa0  cmp r8, r4
 *   0x081cafa2  bls #0x81cafb4
 *   0x081cafa4  adds r4, r7, r4
 *   0x081cafa6  add.w r3, r0, #-1
 *   0x081cafaa  bhs #0x81cafb2
 *   0x081cafac  cmp r8, r4
 *   0x081cafae  bhi.w #0x81cb164
 *   0x081cafb2  mov r0, r3
 *   0x081cafb4  sub.w r4, r4, r8
 *   0x081cafb8  orr.w r0, r0, ip, lsl #16
 *   0x081cafbc  b #0x81caf3e
 *   0x081cafbe  cmp r3, r1
 *   0x081cafc0  bls #0x81cafd6
 *   0x081cafc2  cmp r5, #0
 *   0x081cafc4  beq.w #0x81cb12a
 *   0x081cafc8  movs r6, #0
 *   0x081cafca  strd r0, r1, [r5]
 *   0x081cafce  mov r0, r6
 *   0x081cafd0  mov r1, r6
 *   0x081cafd2  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081cafd6  clz r6, r3
 *   0x081cafda  cmp r6, #0
 *   0x081cafdc  bne #0x81cb074
 *   0x081cafde  cmp r3, r1
 *   0x081cafe0  blo #0x81cafe8
 *   0x081cafe2  cmp r2, r0
 *   0x081cafe4  bhi.w #0x81cb158
 *   0x081cafe8  subs r4, r0, r2
 *   0x081cafea  sbc.w r1, r1, r3
 *   0x081cafee  movs r0, #1
 *   0x081caff0  mov ip, r1
 *   0x081caff2  cmp r5, #0
 *   0x081caff4  beq #0x81caf48
 *   0x081caff6  strd r4, ip, [r5]
 *   0x081caffa  b #0x81caf48
 *   0x081caffc  rsb.w r3, r2, #0x20
 *   0x081cb000  lsr.w r6, r0, r3
 *   0x081cb004  lsls r7, r2
 *   0x081cb006  lsl.w r0, r1, r2
 *   0x081cb00a  lsr.w lr, r7, #0x10
 *   0x081cb00e  lsrs r1, r3
 *   0x081cb010  orrs r0, r6
 *   0x081cb012  lsrs r3, r0, #0x10
 *   0x081cb014  udiv r6, r1, lr
 *   0x081cb018  uxth.w r8, r7
 *   0x081cb01c  mls r1, lr, r6, r1
 *   0x081cb020  orr.w r3, r3, r1, lsl #16
 *   0x081cb024  mul r1, r6, r8
 *   0x081cb028  cmp r1, r3
 *   0x081cb02a  lsl.w r4, r4, r2
 *   0x081cb02e  bls #0x81cb044
 *   0x081cb030  adds r3, r7, r3
 *   0x081cb032  add.w ip, r6, #-1
 *   0x081cb036  bhs.w #0x81cb154
 *   0x081cb03a  cmp r1, r3
 *   0x081cb03c  bls.w #0x81cb154
 *   0x081cb040  subs r6, #2
 *   0x081cb042  add r3, r7
 *   0x081cb044  subs r3, r3, r1
 *   0x081cb046  uxth r1, r0
 *   0x081cb048  udiv r0, r3, lr
 *   0x081cb04c  mls r3, lr, r0, r3
 *   0x081cb050  orr.w r1, r1, r3, lsl #16
 *   0x081cb054  mul r3, r0, r8
 *   0x081cb058  cmp r3, r1
 *   0x081cb05a  bls #0x81cb06c
 *   0x081cb05c  adds r1, r7, r1
 *   0x081cb05e  add.w ip, r0, #-1
 *   0x081cb062  bhs #0x81cb14c
 *   0x081cb064  cmp r3, r1
 *   0x081cb066  bls #0x81cb14c
 *   0x081cb068  subs r0, #2
 *   0x081cb06a  add r1, r7
 *   0x081cb06c  subs r3, r1, r3
 *   0x081cb06e  orr.w r6, r0, r6, lsl #16
 *   0x081cb072  b #0x81caf66
 *   0x081cb074  rsb.w ip, r6, #0x20
 *   0x081cb078  lsl.w r4, r3, r6
 *   0x081cb07c  lsr.w r3, r2, ip
 *   0x081cb080  orrs r4, r3
 *   0x081cb082  lsr.w r7, r0, ip
 *   0x081cb086  lsl.w r3, r1, r6
 *   0x081cb08a  lsr.w lr, r4, #0x10
 *   0x081cb08e  lsr.w r1, r1, ip
 *   0x081cb092  orrs r7, r3
 *   0x081cb094  lsrs r3, r7, #0x10
 *   0x081cb096  udiv sb, r1, lr
 *   0x081cb09a  uxth.w r8, r4
 *   0x081cb09e  mls r1, lr, sb, r1
 *   0x081cb0a2  orr.w r1, r3, r1, lsl #16
 *   0x081cb0a6  mul sl, sb, r8
 *   0x081cb0aa  cmp sl, r1
 *   0x081cb0ac  lsl.w r2, r2, r6
 *   0x081cb0b0  lsl.w r3, r0, r6
 *   0x081cb0b4  bls #0x81cb0c8
 *   0x081cb0b6  adds r1, r4, r1
 *   0x081cb0b8  add.w r0, sb, #-1
 *   0x081cb0bc  bhs #0x81cb150
 *   0x081cb0be  cmp sl, r1
 *   0x081cb0c0  bls #0x81cb150
 *   0x081cb0c2  sub.w sb, sb, #2
 *   0x081cb0c6  add r1, r4
 *   0x081cb0c8  sub.w r1, r1, sl
 *   0x081cb0cc  uxth r7, r7
 *   0x081cb0ce  udiv r0, r1, lr
 *   0x081cb0d2  mls r1, lr, r0, r1
 *   0x081cb0d6  orr.w r7, r7, r1, lsl #16
 *   0x081cb0da  mul r8, r0, r8
 *   0x081cb0de  cmp r8, r7
 *   0x081cb0e0  bls #0x81cb0f2
 *   0x081cb0e2  adds r7, r4, r7
 *   0x081cb0e4  add.w r1, r0, #-1
 *   0x081cb0e8  bhs #0x81cb148
 *   0x081cb0ea  cmp r8, r7
 *   0x081cb0ec  bls #0x81cb148
 *   0x081cb0ee  subs r0, #2
 *   0x081cb0f0  add r7, r4
 *   0x081cb0f2  orr.w r0, r0, sb, lsl #16
 *   0x081cb0f6  sub.w r7, r7, r8
 *   0x081cb0fa  umull r8, sb, r0, r2
 *   0x081cb0fe  cmp r7, sb
 *   0x081cb100  mov lr, r8
 *   0x081cb102  mov r1, sb
 *   0x081cb104  blo #0x81cb13c
 *   0x081cb106  beq #0x81cb138
 *   0x081cb108  cbz r5, #0x81cb122
 *   0x081cb10a  subs.w r2, r3, lr
 *   0x081cb10e  sbc.w r7, r7, r1
 *   0x081cb112  lsl.w ip, r7, ip
 *   0x081cb116  lsrs r2, r6
 *   0x081cb118  orr.w r2, ip, r2
 *   0x081cb11c  lsrs r7, r6
 *   0x081cb11e  strd r2, r7, [r5]
 *   0x081cb122  movs r6, #0
 *   0x081cb124  mov r1, r6
 *   0x081cb126  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081cb12a  mov r6, r5
 *   0x081cb12c  mov r0, r5
 *   0x081cb12e  b #0x81caf48
 *   0x081cb130  mov r6, r0
 *   0x081cb132  b #0x81caf08
 *   0x081cb134  mov r0, r3
 *   0x081cb136  b #0x81caf34
 *   0x081cb138  cmp r3, r8
 *   0x081cb13a  bhs #0x81cb108
 *   0x081cb13c  subs.w lr, r8, r2
 *   0x081cb140  sbc.w r1, sb, r4
 *   0x081cb144  subs r0, #1
 *   0x081cb146  b #0x81cb108
 *   0x081cb148  mov r0, r1
 *   0x081cb14a  b #0x81cb0f2
 *   0x081cb14c  mov r0, ip
 *   0x081cb14e  b #0x81cb06c
 *   0x081cb150  mov sb, r0
 *   0x081cb152  b #0x81cb0c8
 *   0x081cb154  mov r6, ip
 *   0x081cb156  b #0x81cb044
 *   0x081cb158  mov r0, r6
 *   0x081cb15a  b #0x81caff2
 *   0x081cb15c  sub.w ip, ip, #2
 *   0x081cb160  add r1, r7
 *   0x081cb162  b #0x81caf8c
 *   0x081cb164  subs r0, #2
 *   0x081cb166  add r4, r7
 *   0x081cb168  b #0x81cafb4
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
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
uint32_t func_081caea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081caea8;
L081caea8:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint32_t *)((_frame + 1024));
    r4 = r0;
    r12 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081cafbe;
L081caeb8:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    if ((!fC || fZ)) goto L081caf4e;
L081caebe:
    r2 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    if (r2 == 0) goto L081caed6;
L081caec4:
    r0 = 0x00000020u - r2;
    r0 = r4 >> (r0 & 0xFFu);
    r1 = sh_lsl(r1, r2);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = sh_lsl(r7, r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = (r0 | r1);
    r4 = sh_lsl(r4, r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L081caed6:
    r8 = r7 >> (0x00000010u & 0xFFu);
    r3 = sh_lsr(r4, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r8 ? (r12 / r8) : 0;
    lr_ = r7 & 0xFFFFu;
    r1 = r12 - r8 * r6;
    r3 = (r3 | sh_lsl(r1, 16u));
    r1 = r6 * lr_;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081caf08;
L081caef4:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r6 + 0xFFFFFFFFu;
    if (fC) goto L081cb130;
L081caefe:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb130;
L081caf04:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r7;
L081caf08:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = r4 & 0xFFFFu;
    r0 = r8 ? (r3 / r8) : 0;
    r3 = r3 - r8 * r0;
    r4 = (r4 | sh_lsl(r3, 16u));
    lr_ = r0 * lr_;
    { int64_t _d = (int64_t)(lr_) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r4)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081caf34;
L081caf20:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r0 + 0xFFFFFFFFu;
    if (fC) goto L081cb134;
L081caf2a:
    { int64_t _d = (int64_t)(lr_) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r4)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb134;
L081caf30:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r7;
L081caf34:
    r0 = (r0 | sh_lsl(r6, 16u));
    r4 = r4 - lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081caf3e:
    if (r5 == 0) goto L081caf48;
L081caf40:
    r4 = sh_lsr(r4, r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r3;
L081caf48:
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081caf4e:
    if (r2 != 0) goto L081caf52;
L081caf50:
    for (;;) { } /* udf: faults, never returns */
L081caf52:
    r2 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081caffc;
L081caf5a:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    lr_ = r7 >> (0x00000010u & 0xFFu);
    r8 = r7 & 0xFFFFu;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081caf66:
    r12 = lr_ ? (r3 / lr_) : 0;
    r1 = sh_lsr(r4, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 - lr_ * r12;
    r1 = (r1 | sh_lsl(r3, 16u));
    r3 = r8 * r12;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081caf8c;
L081caf7c:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r12 + 0xFFFFFFFFu;
    if (fC) goto L081caf8a;
L081caf84:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cb15c;
L081caf8a:
    r12 = r0;
L081caf8c:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r4 & 0xFFFFu;
    r0 = lr_ ? (r1 / lr_) : 0;
    r1 = r1 - lr_ * r0;
    r4 = (r3 | sh_lsl(r1, 16u));
    r8 = r8 * r0;
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cafb4;
L081cafa4:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r0 + 0xFFFFFFFFu;
    if (fC) goto L081cafb2;
L081cafac:
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cb164;
L081cafb2:
    r0 = r3;
L081cafb4:
    r4 = r4 - r8;
    r0 = (r0 | sh_lsl(r12, 16u));
    goto L081caf3e;
L081cafbe:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cafd6;
L081cafc2:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081cb12a;
L081cafc8:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r1;
    r0 = r6;
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cafd6:
    r6 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081cb074;
L081cafde:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081cafe8;
L081cafe2:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cb158;
L081cafe8:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r1) - (r3) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r1;
L081caff2:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081caf48;
L081caff6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r12;
    goto L081caf48;
L081caffc:
    r3 = 0x00000020u - r2;
    r6 = r0 >> (r3 & 0xFFu);
    r7 = sh_lsl(r7, r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r1 << (r2 & 0xFFu);
    lr_ = r7 >> (0x00000010u & 0xFFu);
    r1 = sh_lsr(r1, r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (r0 | r6);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r0, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = lr_ ? (r1 / lr_) : 0;
    r8 = r7 & 0xFFFFu;
    r1 = r1 - lr_ * r6;
    r3 = (r3 | sh_lsl(r1, 16u));
    r1 = r6 * r8;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 << (r2 & 0xFFu);
    if ((!fC || fZ)) goto L081cb044;
L081cb030:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r12 = r6 + 0xFFFFFFFFu;
    if (fC) goto L081cb154;
L081cb03a:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb154;
L081cb040:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r7;
L081cb044:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r0 & 0xFFFFu;
    r0 = lr_ ? (r3 / lr_) : 0;
    r3 = r3 - lr_ * r0;
    r1 = (r1 | sh_lsl(r3, 16u));
    r3 = r0 * r8;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb06c;
L081cb05c:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r12 = r0 + 0xFFFFFFFFu;
    if (fC) goto L081cb14c;
L081cb064:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb14c;
L081cb068:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 + r7;
L081cb06c:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = (r0 | sh_lsl(r6, 16u));
    goto L081caf66;
L081cb074:
    r12 = 0x00000020u - r6;
    r4 = r3 << (r6 & 0xFFu);
    r3 = r2 >> (r12 & 0xFFu);
    r4 = (r4 | r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0 >> (r12 & 0xFFu);
    r3 = r1 << (r6 & 0xFFu);
    lr_ = r4 >> (0x00000010u & 0xFFu);
    r1 = r1 >> (r12 & 0xFFu);
    r7 = (r7 | r3);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r7, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = lr_ ? (r1 / lr_) : 0;
    r8 = r4 & 0xFFFFu;
    r1 = r1 - lr_ * r9;
    r1 = (r3 | sh_lsl(r1, 16u));
    r10 = r9 * r8;
    { int64_t _d = (int64_t)(r10) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r1)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 << (r6 & 0xFFu);
    r3 = r0 << (r6 & 0xFFu);
    if ((!fC || fZ)) goto L081cb0c8;
L081cb0b6:
    { uint64_t _s = (uint64_t)(r4) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r9 + 0xFFFFFFFFu;
    if (fC) goto L081cb150;
L081cb0be:
    { int64_t _d = (int64_t)(r10) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r1)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb150;
L081cb0c2:
    r9 = r9 - 0x00000002u;
    r1 = r1 + r4;
L081cb0c8:
    r1 = r1 - r10;
    r7 = r7 & 0xFFFFu;
    r0 = lr_ ? (r1 / lr_) : 0;
    r1 = r1 - lr_ * r0;
    r7 = (r7 | sh_lsl(r1, 16u));
    r8 = r0 * r8;
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb0f2;
L081cb0e2:
    { uint64_t _s = (uint64_t)(r4) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r0 + 0xFFFFFFFFu;
    if (fC) goto L081cb148;
L081cb0ea:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081cb148;
L081cb0ee:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r7 = r7 + r4;
L081cb0f2:
    r0 = (r0 | sh_lsl(r9, 16u));
    r7 = r7 - r8;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r2; r8 = (uint32_t)_p; r9 = (uint32_t)(_p >> 32); }
    { int64_t _d = (int64_t)(r7) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r9)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r8;
    r1 = r9;
    if (!fC) goto L081cb13c;
L081cb106:
    if (fZ) goto L081cb138;
L081cb108:
    if (r5 == 0) goto L081cb122;
L081cb10a:
    { int64_t _d = (int64_t)(r3) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (lr_)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r7) - (r1) - (1 - fC);
      _res = (uint32_t)_d; }
    r7 = _res;
    r12 = r7 << (r12 & 0xFFu);
    r2 = sh_lsr(r2, r6);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r12 | r2);
    r7 = sh_lsr(r7, r6);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r7;
L081cb122:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cb12a:
    r6 = r5;
    r0 = r5;
    goto L081caf48;
L081cb130:
    r6 = r0;
    goto L081caf08;
L081cb134:
    r0 = r3;
    goto L081caf34;
L081cb138:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081cb108;
L081cb13c:
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r9) - (r4) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L081cb108;
L081cb148:
    r0 = r1;
    goto L081cb0f2;
L081cb14c:
    r0 = r12;
    goto L081cb06c;
L081cb150:
    r9 = r0;
    goto L081cb0c8;
L081cb154:
    r6 = r12;
    goto L081cb044;
L081cb158:
    r0 = r6;
    goto L081caff2;
L081cb15c:
    r12 = r12 - 0x00000002u;
    r1 = r1 + r7;
    goto L081caf8c;
L081cb164:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r7;
    goto L081cafb4;
    return r0;
}
