/*
 * func_0827127c — S865 CM4 image, flash 0x0827127C, 462 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827127c  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08271280  mov r4, r0
 *   0x08271282  sub sp, #0x48
 *   0x08271284  bl #0x82832d0
 *   0x08271288  cbnz r4, #0x827129a
 *   0x0827128a  ldr r2, [pc, #0x1c0]
 *   0x0827128c  movw r3, #0xaad
 *   0x08271290  add.w r1, r2, #0x49
 *   0x08271294  mov r0, r4
 *   0x08271296  bl #0x81fc7fc
 *   0x0827129a  ldrb r3, [r4, #9]
 *   0x0827129c  lsls r6, r3, #0x1f
 *   0x0827129e  bpl #0x82712b4
 *   0x082712a0  ldr.w r0, [r4, #0xa]
 *   0x082712a4  cbnz r0, #0x82712b4
 *   0x082712a6  ldr r2, [pc, #0x1a8]
 *   0x082712a8  movw r3, #0xaae
 *   0x082712ac  add.w r1, r2, #0x49
 *   0x082712b0  bl #0x81fc7fc
 *   0x082712b4  ldrb r3, [r4, #9]
 *   0x082712b6  lsls r5, r3, #0x1e
 *   0x082712b8  bpl #0x82712ce
 *   0x082712ba  ldr.w r0, [r4, #0xe]
 *   0x082712be  cbnz r0, #0x82712ce
 *   0x082712c0  ldr r2, [pc, #0x190]
 *   0x082712c2  mov.w r3, #0xab0
 *   0x082712c6  add.w r1, r2, #0x49
 *   0x082712ca  bl #0x81fc7fc
 *   0x082712ce  ldrb r3, [r4, #9]
 *   0x082712d0  lsls r0, r3, #0x1d
 *   0x082712d2  bpl #0x82712e8
 *   0x082712d4  ldr.w r0, [r4, #0x12]
 *   0x082712d8  cbnz r0, #0x82712e8
 *   0x082712da  ldr r2, [pc, #0x17c]
 *   0x082712dc  movw r3, #0xab2
 *   0x082712e0  add.w r1, r2, #0x49
 *   0x082712e4  bl #0x81fc7fc
 *   0x082712e8  add.w r8, sp, #0xc
 *   0x082712ec  movs r2, #0x3a
 *   0x082712ee  movs r1, #0
 *   0x082712f0  mov r0, r8
 *   0x082712f2  ldrb.w sb, [r4, #9]
 *   0x082712f6  bl #0x82665c0
 *   0x082712fa  adds r0, r4, #2
 *   0x082712fc  bl #0x8281a24
 *   0x08271300  cbz r0, #0x8271314
 *   0x08271302  ldr r1, [pc, #0x158]
 *   0x08271304  movs r2, #0
 *   0x08271306  ldr r0, [pc, #0x158]
 *   0x08271308  ldr r4, [pc, #0x158]
 *   0x0827130a  bl #0x81fc310
 *   0x0827130e  bl #0x82832ec
 *   0x08271312  b #0x8271334
 *   0x08271314  ldr r1, [pc, #0x150]
 *   0x08271316  mov.w r2, #0xac0
 *   0x0827131a  movs r0, #1
 *   0x0827131c  bl #0x82828f4
 *   0x08271320  mov r1, r0
 *   0x08271322  cbnz r0, #0x827133c
 *   0x08271324  mov r2, r0
 *   0x08271326  ldr r1, [pc, #0x144]
 *   0x08271328  ldr r0, [pc, #0x134]
 *   0x0827132a  ldr r4, [pc, #0x144]
 *   0x0827132c  bl #0x81fc310
 *   0x08271330  bl #0x82832ec
 *   0x08271334  mov r0, r4
 *   0x08271336  add sp, #0x48
 *   0x08271338  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0827133c  movw r3, #0xac6
 *   0x08271340  ldr r2, [pc, #0x124]
 *   0x08271342  movs r0, #1
 *   0x08271344  bl #0x828298c
 *   0x08271348  mov r1, r4
 *   0x0827134a  movs r2, #0xa
 *   0x0827134c  mov r0, r8
 *   0x0827134e  bl #0x8283798
 *   0x08271352  ldrb r3, [r4, #9]
 *   0x08271354  lsls r1, r3, #0x1f
 *   0x08271356  bpl #0x827139e
 *   0x08271358  ldr.w r1, [r4, #0xa]
 *   0x0827135c  movs r2, #0x10
 *   0x0827135e  add.w r0, sp, #0x16
 *   0x08271362  bl #0x8283798
 *   0x08271366  add.w r6, sp, #0x26
 *   0x0827136a  ldrb r3, [r4, #9]
 *   0x0827136c  lsls r2, r3, #0x1e
 *   0x0827136e  bpl #0x827137e
 *   0x08271370  mov r0, r6
 *   0x08271372  ldr.w r1, [r4, #0xe]
 *   0x08271376  movs r2, #0x10
 *   0x08271378  bl #0x8283798
 *   0x0827137c  adds r6, #0x10
 *   0x0827137e  ldrb r3, [r4, #9]
 *   0x08271380  lsls r3, r3, #0x1d
 *   0x08271382  bpl #0x8271390
 *   0x08271384  ldr.w r1, [r4, #0x12]
 *   0x08271388  movs r2, #0x10
 *   0x0827138a  mov r0, r6
 *   0x0827138c  bl #0x8283798
 *   0x08271390  ldr r6, [pc, #0xe0]
 *   0x08271392  ldr.w r7, [r6, #0x130]
 *   0x08271396  cbz r7, #0x82713a4
 *   0x08271398  ldr r1, [pc, #0xdc]
 *   0x0827139a  movs r2, #0
 *   0x0827139c  b #0x8271306
 *   0x0827139e  add.w r6, sp, #0x16
 *   0x082713a2  b #0x827136a
 *   0x082713a4  ubfx r2, sb, #1, #1
 *   0x082713a8  and r5, sb, #1
 *   0x082713ac  add r5, r2
 *   0x082713ae  ubfx sb, sb, #2, #1
 *   0x082713b2  add r5, sb
 *   0x082713b4  lsls r5, r5, #4
 *   0x082713b6  ldr r2, [pc, #0xb0]
 *   0x082713b8  movw r3, #0xadd
 *   0x082713bc  add.w r1, r5, #0xd
 *   0x082713c0  mov r0, r7
 *   0x082713c2  bl #0x82822e4
 *   0x082713c6  str.w r0, [r6, #0x130]
 *   0x082713ca  cbnz r0, #0x82713de
 *   0x082713cc  mov r2, r0
 *   0x082713ce  ldr r1, [pc, #0xac]
 *   0x082713d0  ldr r0, [pc, #0x8c]
 *   0x082713d2  ldr r4, [pc, #0xac]
 *   0x082713d4  bl #0x81fc310
 *   0x082713d8  bl #0x82832ec
 *   0x082713dc  b #0x8271334
 *   0x082713de  movw sl, #0x2043
 *   0x082713e2  strh.w sl, [r0]
 *   0x082713e6  ldr.w r3, [r6, #0x130]
 *   0x082713ea  add.w r2, r5, #0xa
 *   0x082713ee  uxtb.w sb, r2
 *   0x082713f2  strb.w sb, [r3, #2]
 *   0x082713f6  ldr.w r0, [r6, #0x130]
 *   0x082713fa  mov r1, r8
 *   0x082713fc  adds r0, #3
 *   0x082713fe  bl #0x8283798
 *   0x08271402  movs r0, #1
 *   0x08271404  bl #0x8271234
 *   0x08271408  ldrb r3, [r4, #1]
 *   0x0827140a  ldr r2, [pc, #0x78]
 *   0x0827140c  strh.w sl, [sp, #4]
 *   0x08271410  mov r1, r7
 *   0x08271412  add r0, sp, #4
 *   0x08271414  strb.w sb, [sp, #6]
 *   0x08271418  str.w r8, [sp, #7]
 *   0x0827141c  strb.w r3, [r6, #0x28]
 *   0x08271420  bl #0x826bfb0
 *   0x08271424  mov r4, r0
 *   0x08271426  cbz r0, #0x8271444
 *   0x08271428  ldr.w r1, [r6, #0x130]
 *   0x0827142c  ldr r2, [pc, #0x38]
 *   0x0827142e  mov r0, r7
 *   0x08271430  movw r3, #0xaf1
 *   0x08271434  bl #0x82824b0
 *   0x08271438  movs r1, #1
 *   0x0827143a  mov r0, r7
 *   0x0827143c  str.w r7, [r6, #0x130]
 *   0x08271440  bl #0x827117c
 *   0x08271444  bl #0x82832ec
 *   0x08271448  b #0x8271334
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827127c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827127c;
L0827127c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L0827129a;
L0827128a:
    r2 = 0x060D58B3u;
    r3 = 0x0AADu;
    r1 = r2 + 0x00000049u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827129a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r6 = sh_lsl(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082712b4;
L082712a0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    if (r0 != 0) goto L082712b4;
L082712a6:
    r2 = 0x060D591Fu;
    r3 = 0x0AAEu;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082712b4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r5 = sh_lsl(r3, 0x0000001Eu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082712ce;
L082712ba:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    if (r0 != 0) goto L082712ce;
L082712c0:
    r2 = 0x060D59DCu;
    r3 = 0x00000AB0u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082712ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = sh_lsl(r3, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082712e8;
L082712d4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    if (r0 != 0) goto L082712e8;
L082712da:
    r2 = 0x060D5A99u;
    r3 = 0x0AB2u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082712e8:
    r8 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000000Cu;
    r2 = 0x0000003Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = ext_082665c0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281a24(r0, r1, r2, r3);
    if (r0 == 0) goto L08271314;
L08271302:
    r1 = 0x060491B2u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08271306:
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271334;
L08271314:
    r1 = 0x0832C44Du;
    r2 = 0x00000AC0u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0827133c;
L08271324:
    r2 = r0;
    r1 = 0x06049177u;
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08271334:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827133c:
    r3 = 0x0AC6u;
    r2 = 0x0832C44Du;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827139e;
L08271358:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000016u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r6 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000026u;
L0827136a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827137e;
L08271370:
    r0 = r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08283798(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0827137e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08271390;
L08271384:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08283798(r0, r1, r2, r3);
L08271390:
    r6 = 0x14241518u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304));
    if (r7 == 0) goto L082713a4;
L08271398:
    r1 = 0x06049117u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08271306;
L0827139e:
    r6 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000016u;
    goto L0827136a;
L082713a4:
    r2 = (r9 >> 1) & 0x00000001u;
    r5 = (r9 & 0x00000001u);
    r5 = r5 + r2;
    r9 = (r9 >> 2) & 0x00000001u;
    r5 = r5 + r9;
    r5 = sh_lsl(r5, 0x00000004u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x0832C44Du;
    r3 = 0x0ADDu;
    r1 = r5 + 0x0000000Du;
    r0 = r7;
    r0 = ext_082822e4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304)) = (uint32_t)r0;
    if (r0 != 0) goto L082713de;
L082713cc:
    r2 = r0;
    r1 = 0x060490C3u;
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271334;
L082713de:
    r10 = 0x2043u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304));
    r2 = r5 + 0x0000000Au;
    r9 = r2 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r9;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304));
    r1 = r8;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271234(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x08272405u;
    *(volatile uint16_t *)((_frame + 924)) = (uint16_t)r10;
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000004u;
    *(volatile uint8_t *)((_frame + 926)) = (uint8_t)r9;
    *(volatile uint32_t *)((_frame + 927)) = (uint32_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 40)) = (uint8_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08271444;
L08271428:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304));
    r2 = 0x0832C44Du;
    r0 = r7;
    r3 = 0x0AF1u;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304)) = (uint32_t)r7;
    r0 = ext_0827117c(r0, r1, r2, r3);
L08271444:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271334;
    return r0;
}
