/*
 * func_08295798 — S865 CM4 image, flash 0x08295798, 444 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295798  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0829579c  sub sp, #0x1c
 *   0x0829579e  mov r5, r0
 *   0x082957a0  ldrh.w fp, [sp, #0x40]
 *   0x082957a4  str r2, [sp, #0x14]
 *   0x082957a6  mov r6, r1
 *   0x082957a8  mov sl, r3
 *   0x082957aa  bl #0x82832d0
 *   0x082957ae  cbnz r5, #0x82957be
 *   0x082957b0  bl #0x82832ec
 *   0x082957b4  ldr r4, [pc, #0x19c]
 *   0x082957b6  mov r0, r4
 *   0x082957b8  add sp, #0x1c
 *   0x082957ba  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082957be  mov r1, r5
 *   0x082957c0  movs r0, #0xd
 *   0x082957c2  bl #0x8282898
 *   0x082957c6  cmp r0, #0
 *   0x082957c8  bne #0x82957b0
 *   0x082957ca  ldr r2, [sp, #0x14]
 *   0x082957cc  mov r1, r6
 *   0x082957ce  mov r0, r5
 *   0x082957d0  bl #0x829572c
 *   0x082957d4  mov r4, r0
 *   0x082957d6  cbz r0, #0x82957f0
 *   0x082957d8  ldrb r3, [r5, #0xc]
 *   0x082957da  str r3, [sp]
 *   0x082957dc  ldr r3, [pc, #0x178]
 *   0x082957de  ldr r1, [pc, #0x17c]
 *   0x082957e0  ldrb r3, [r3, #8]
 *   0x082957e2  ldr r0, [pc, #0x17c]
 *   0x082957e4  movs r2, #2
 *   0x082957e6  bl #0x81fc310
 *   0x082957ea  bl #0x82832ec
 *   0x082957ee  b #0x82957b6
 *   0x082957f0  ldrb r3, [r6]
 *   0x082957f2  cmp r3, #0x81
 *   0x082957f4  beq #0x8295846
 *   0x082957f6  cmp r3, #0x87
 *   0x082957f8  bne #0x8295804
 *   0x082957fa  ldr r0, [r5, #4]
 *   0x082957fc  bl #0x8296290
 *   0x08295800  adds r4, r0, #5
 *   0x08295802  uxth r4, r4
 *   0x08295804  ldrh r3, [r6, #2]
 *   0x08295806  ldr r1, [pc, #0x15c]
 *   0x08295808  add.w sb, fp, #4
 *   0x0829580c  add.w r0, r3, sb
 *   0x08295810  add r4, r0
 *   0x08295812  uxth r4, r4
 *   0x08295814  adds r7, r4, #3
 *   0x08295816  strd r3, r4, [sp, #4]
 *   0x0829581a  bic r7, r7, #3
 *   0x0829581e  ldrb r3, [r6]
 *   0x08295820  str r3, [sp]
 *   0x08295822  ldr r0, [pc, #0x13c]
 *   0x08295824  mov r3, r5
 *   0x08295826  movs r2, #4
 *   0x08295828  uxth r7, r7
 *   0x0829582a  bl #0x81fc310
 *   0x0829582e  cmp.w r7, #0x3f0
 *   0x08295832  bls #0x829584a
 *   0x08295834  ldr r1, [pc, #0x130]
 *   0x08295836  ldr r0, [pc, #0x128]
 *   0x08295838  ldr r4, [pc, #0x130]
 *   0x0829583a  movs r2, #0
 *   0x0829583c  bl #0x81fc310
 *   0x08295840  bl #0x82832ec
 *   0x08295844  b #0x82957b6
 *   0x08295846  movs r4, #2
 *   0x08295848  b #0x8295804
 *   0x0829584a  cmp.w r7, #0x1fc
 *   0x0829584e  bhi #0x8295878
 *   0x08295850  ldrb r3, [r6]
 *   0x08295852  cmp r3, #0x88
 *   0x08295854  beq #0x8295882
 *   0x08295856  add.w r1, r7, #9
 *   0x0829585a  movs r0, #0
 *   0x0829585c  bl #0x8281af0
 *   0x08295860  add.w r8, r0, #9
 *   0x08295864  cbnz r0, #0x829588a
 *   0x08295866  mov r2, r0
 *   0x08295868  ldr r1, [pc, #0x104]
 *   0x0829586a  ldr r0, [pc, #0xf4]
 *   0x0829586c  ldr r4, [pc, #0x104]
 *   0x0829586e  bl #0x81fc310
 *   0x08295872  bl #0x82832ec
 *   0x08295876  b #0x82957b6
 *   0x08295878  bl #0x826bbac
 *   0x0829587c  cmp r0, #0
 *   0x0829587e  beq #0x8295850
 *   0x08295880  b #0x8295834
 *   0x08295882  ldrh r3, [r6, #2]
 *   0x08295884  cmp r3, #3
 *   0x08295886  bls #0x8295856
 *   0x08295888  b #0x8295834
 *   0x0829588a  ldrb r3, [r6]
 *   0x0829588c  strb r3, [r0, #9]
 *   0x0829588e  ldrb r3, [r5, #0xf]
 *   0x08295890  strb r7, [r0, #0xb]
 *   0x08295892  subs r4, r7, r4
 *   0x08295894  lsls r4, r4, #2
 *   0x08295896  and r3, r3, #0xf
 *   0x0829589a  and r4, r4, #0xc
 *   0x0829589e  orr.w r4, r4, r3, lsl #4
 *   0x082958a2  lsrs r3, r7, #8
 *   0x082958a4  strb r4, [r0, #0xa]
 *   0x082958a6  strb r3, [r0, #0xc]
 *   0x082958a8  cmp.w fp, #0
 *   0x082958ac  beq #0x82958be
 *   0x082958ae  cmp.w sl, #0
 *   0x082958b2  beq #0x82958be
 *   0x082958b4  mov r2, fp
 *   0x082958b6  mov r1, sl
 *   0x082958b8  adds r0, #0xd
 *   0x082958ba  bl #0x8283798
 *   0x082958be  ldrb r3, [r6]
 *   0x082958c0  cmp r3, #0x81
 *   0x082958c2  add.w r4, r8, sb
 *   0x082958c6  bne #0x8295924
 *   0x082958c8  ldr r0, [r5, #4]
 *   0x082958ca  adds r0, #0x23
 *   0x082958cc  bl #0x8297fa0
 *   0x082958d0  strh r0, [r5, #8]
 *   0x082958d2  strb.w r0, [r8, sb]
 *   0x082958d6  lsrs r0, r0, #8
 *   0x082958d8  strb r0, [r4, #1]
 *   0x082958da  adds r4, #2
 *   0x082958dc  ldrh r2, [r6, #2]
 *   0x082958de  ldr r1, [r6, #4]
 *   0x082958e0  mov r0, r4
 *   0x082958e2  bl #0x8283798
 *   0x082958e6  ldr r3, [sp, #0x14]
 *   0x082958e8  cbz r3, #0x829594c
 *   0x082958ea  ldrb r2, [r6]
 *   0x082958ec  add.w r3, r2, #0x7f
 *   0x082958f0  uxtb r3, r3
 *   0x082958f2  cmp r3, #1
 *   0x082958f4  bls #0x8295950
 *   0x082958f6  cmp r2, #0x85
 *   0x082958f8  ite ne
 *   0x082958fa  movs r1, #8
 *   0x082958fc  movs r1, #9
 *   0x082958fe  ldr r0, [r5, #4]
 *   0x08295900  mov r3, r7
 *   0x08295902  mov r2, r8
 *   0x08295904  bl #0x8279fc0
 *   0x08295908  mov r4, r0
 *   0x0829590a  cbz r0, #0x8295914
 *   0x0829590c  ldr r3, [pc, #0x68]
 *   0x0829590e  cmp r0, r3
 *   0x08295910  bne.w #0x82957ea
 *   0x08295914  ldrb r3, [r5, #0xf]
 *   0x08295916  adds r2, r3, #1
 *   0x08295918  and r2, r2, #7
 *   0x0829591c  bfi r3, r2, #0, #4
 *   0x08295920  strb r3, [r5, #0xf]
 *   0x08295922  b #0x82957ea
 *   0x08295924  cmp r3, #0x87
 *   0x08295926  bne #0x82958dc
 *   0x08295928  movs r3, #2
 *   0x0829592a  strb.w r3, [r8, sb]
 *   0x0829592e  movs r3, #0
 *   0x08295930  strb r3, [r4, #1]
 *   0x08295932  adds r1, r4, #2
 *   0x08295934  ldr r0, [r5, #4]
 *   0x08295936  bl #0x8296330
 *   0x0829593a  movs r3, #0x11
 *   0x0829593c  strb r3, [r0]
 *   0x0829593e  ldrh r3, [r6, #2]
 *   0x08295940  strb r3, [r0, #1]
 *   0x08295942  ldrh r3, [r6, #2]
 *   0x08295944  lsrs r3, r3, #8
 *   0x08295946  strb r3, [r0, #2]
 *   0x08295948  adds r4, r0, #3
 *   0x0829594a  b #0x82958dc
 *   0x0829594c  movs r1, #8
 *   0x0829594e  b #0x82958fe
 *   0x08295950  movs r1, #9
 *   0x08295952  b #0x82958fe
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bbac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829572c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296330(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297fa0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08295798(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295798;
L08295798:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r11 = *(volatile uint16_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r6 = r1;
    r10 = r3;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r5 != 0) goto L082957be;
L082957b0:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L082957b6:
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
L082957be:
    r1 = r5;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282898(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082957b0;
L082957ca:
    r2 = *(volatile uint32_t *)((_frame + 980));
    r1 = r6;
    r0 = r5;
    r0 = ext_0829572c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082957f0;
L082957d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = 0x1424193Cu;
    r1 = 0x060314BDu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = 0x0832E2E4u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L082957ea:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082957b6;
L082957f0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000081u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295846;
L082957f6:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295804;
L082957fa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08296290(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFFFu;
L08295804:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r1 = 0x06031455u;
    r9 = r11 + 0x00000004u;
    r0 = r3 + r9;
    r4 = r4 + r0;
    r4 = r4 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r4;
    r7 = (r7 & ~0x00000003u);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r0 = 0x0832E2E4u;
    r3 = r5;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 & 0xFFFFu;
    r0 = ext_081fc310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x000003F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000003F0u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829584a;
L08295834:
    r1 = 0x0603140Eu;
    r0 = 0x0832E2E4u;
    r4 = 0x03FFFFFAu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082957b6;
L08295846:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295804;
L0829584a:
    { int64_t _d = (int64_t)(r7) - (0x000001FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000001FCu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08295878;
L08295850:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000088u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000088u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295882;
L08295856:
    r1 = r7 + 0x00000009u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r8 = r0 + 0x00000009u;
    if (r0 != 0) goto L0829588a;
L08295866:
    r2 = r0;
    r1 = 0x060313D8u;
    r0 = 0x0832E2E4u;
    r4 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082957b6;
L08295878:
    r0 = ext_0826bbac(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295850;
L08295880:
    goto L08295834;
L08295882:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08295856;
L08295888:
    goto L08295834;
L0829588a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = sh_lsl(r4, 0x00000002u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & 0x0000000Fu);
    r4 = (r4 & 0x0000000Cu);
    r4 = (r4 | sh_lsl(r3, 4u));
    r3 = sh_lsr(r7, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082958be;
L082958ae:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082958be;
L082958b4:
    r2 = r11;
    r1 = r10;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Du);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Du) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
L082958be:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000081u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r8 + r9;
    if (!fZ) goto L08295924;
L082958c8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08297fa0(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r9)) = (uint8_t)r0;
    r0 = sh_lsr(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r0;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082958dc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    if (r3 == 0) goto L0829594c;
L082958ea:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r2 + 0x0000007Fu;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08295950;
L082958f6:
    { int64_t _d = (int64_t)(r2) - (0x00000085u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000085u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000008u;
    }
    if (fZ) {
        r1 = 0x00000009u;
    }
L082958fe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = r7;
    r2 = r8;
    r0 = ext_08279fc0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08295914;
L0829590c:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082957ea;
L08295914:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & 0x00000007u);
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15)) = (uint8_t)r3;
    goto L082957ea;
L08295924:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082958dc;
L08295928:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r9)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08296330(r0, r1, r2, r3);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = sh_lsr(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082958dc;
L0829594c:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082958fe;
L08295950:
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082958fe;
    return r0;
}
