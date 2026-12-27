/*
 * fn_08305e2c — S865 CM4 image, flash 0x08305E2C, 406 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08305e2c  ldr r5, [r4]
 *   0x08305e2e  ldr r0, [r1]
 *   0x08305e30  lsls r6, r5, #0x18
 *   0x08305e32  add.w r3, r0, #4
 *   0x08305e36  bpl #0x8305e4e
 *   0x08305e38  ldr r5, [r0]
 *   0x08305e3a  str r3, [r1]
 *   0x08305e3c  cmp r5, #0
 *   0x08305e3e  bge #0x8305e48
 *   0x08305e40  movs r3, #0x2d
 *   0x08305e42  rsbs r5, r5, #0
 *   0x08305e44  strb.w r3, [r4, #0x43]
 *   0x08305e48  ldr r0, [pc, #0x178]
 *   0x08305e4a  movs r3, #0xa
 *   0x08305e4c  b #0x8305e82
 *   0x08305e4e  tst.w r5, #0x40
 *   0x08305e52  ldr r5, [r0]
 *   0x08305e54  str r3, [r1]
 *   0x08305e56  it ne
 *   0x08305e58  sxth r5, r5
 *   0x08305e5a  b #0x8305e3c
 *   0x08305e82  ldr r6, [r4, #4]
 *   0x08305e84  str r6, [r4, #8]
 *   0x08305e86  cmp r6, #0
 *   0x08305e88  ittt ge
 *   0x08305e8a  ldr r1, [r4]
 *   0x08305e8c  bic r1, r1, #4
 *   0x08305e90  str r1, [r4]
 *   0x08305e92  cbnz r5, #0x8305e98
 *   0x08305e94  cmp r6, #0
 *   0x08305e96  beq #0x8305f34
 *   0x08305e98  mov r6, r2
 *   0x08305e9a  udiv r1, r5, r3
 *   0x08305e9e  mls r7, r3, r1, r5
 *   0x08305ea2  ldrb r7, [r0, r7]
 *   0x08305ea4  strb r7, [r6, #-0x1]!
 *   0x08305ea8  mov r7, r5
 *   0x08305eaa  cmp r3, r7
 *   0x08305eac  mov r5, r1
 *   0x08305eae  bls #0x8305e9a
 *   0x08305eb0  cmp r3, #8
 *   0x08305eb2  bne #0x8305ecc
 *   0x08305eb4  ldr r3, [r4]
 *   0x08305eb6  lsls r7, r3, #0x1f
 *   0x08305eb8  bpl #0x8305ecc
 *   0x08305eba  ldr r3, [r4, #0x10]
 *   0x08305ebc  ldr r1, [r4, #4]
 *   0x08305ebe  cmp r1, r3
 *   0x08305ec0  ittt le
 *   0x08305ec2  movs r3, #0x30
 *   0x08305ec4  strb r3, [r6, #-0x1]
 *   0x08305ec8  add.w r6, r6, #-1
 *   0x08305ecc  subs r2, r2, r6
 *   0x08305ece  str r2, [r4, #0x10]
 *   0x08305ed0  str.w sl, [sp]
 *   0x08305ed4  mov r3, sb
 *   0x08305ed6  add r2, sp, #0xc
 *   0x08305ed8  mov r1, r4
 *   0x08305eda  mov r0, r8
 *   0x08305edc  bl #0x8305ca4
 *   0x08305ee0  adds r0, #1
 *   0x08305ee2  bne #0x8305f7e
 *   0x08305ee4  mov.w r0, #-1
 *   0x08305ee8  add sp, #0x10
 *   0x08305eea  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08305f34  mov r6, r2
 *   0x08305f36  b #0x8305eb0
 *   0x08305f7e  ldr r3, [r4, #0x10]
 *   0x08305f80  mov r2, r6
 *   0x08305f82  mov r1, sb
 *   0x08305f84  mov r0, r8
 *   0x08305f86  blx sl
 *   0x08305f88  adds r0, #1
 *   0x08305f8a  beq #0x8305ee4
 *   0x08305f8c  ldr r3, [r4]
 *   0x08305f8e  lsls r3, r3, #0x1e
 *   0x08305f90  bmi #0x8305fba
 *   0x08305f92  ldr r0, [r4, #0xc]
 *   0x08305f94  ldr r3, [sp, #0xc]
 *   0x08305f96  cmp r0, r3
 *   0x08305f98  it lt
 *   0x08305f9a  mov r0, r3
 *   0x08305f9c  b #0x8305ee8
 *   0x08305f9e  movs r3, #1
 *   0x08305fa0  mov r2, r6
 *   0x08305fa2  mov r1, sb
 *   0x08305fa4  mov r0, r8
 *   0x08305fa6  blx sl
 *   0x08305fa8  adds r0, #1
 *   0x08305faa  beq #0x8305ee4
 *   0x08305fac  adds r5, #1
 *   0x08305fae  ldr r3, [r4, #0xc]
 *   0x08305fb0  ldr r1, [sp, #0xc]
 *   0x08305fb2  subs r3, r3, r1
 *   0x08305fb4  cmp r3, r5
 *   0x08305fb6  bgt #0x8305f9e
 *   0x08305fb8  b #0x8305f92
 *   0x08305fba  movs r5, #0
 *   0x08305fbc  add.w r6, r4, #0x19
 *   0x08305fc0  b #0x8305fae
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305ca4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08305e2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08305e2c;
L08305e2c:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r6 = sh_lsl(r5, 0x00000018u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r0 + 0x00000004u;
    if (!fN) goto L08305e4e;
L08305e38:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
L08305e3c:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08305e48;
L08305e40:
    r3 = 0x0000002Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 67)) = (uint8_t)r3;
L08305e48:
    r0 = 0x083386D4u;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08305e82;
L08305e4e:
    _res = (r5 & 0x00000040u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = (uint32_t)((int32_t)(r5 << 16) >> 16);
    }
    goto L08305e3c;
L08305e82:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    }
    if ((fN == fV)) {
        r1 = (r1 & ~0x00000004u);
    }
    if ((fN == fV)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r1;
    }
    if (r5 != 0) goto L08305e98;
L08305e94:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08305f34;
L08305e98:
    r6 = r2;
L08305e9a:
    r1 = r3 ? (r5 / r3) : 0;
    r7 = r5 - r3 * r1;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r7));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r6 + -1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r7;
    r6 = (uint32_t)_ea;
    r7 = r5;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    if ((!fC || fZ)) goto L08305e9a;
L08305eb0:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08305ecc;
L08305eb4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = sh_lsl(r3, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08305ecc;
L08305eba:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r3 = 0x00000030u;
    }
    if ((fZ || (fN != fV))) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1)) = (uint8_t)r3;
    }
    if ((fZ || (fN != fV))) {
        r6 = r6 + 0xFFFFFFFFu;
    }
L08305ecc:
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r10;
    r3 = r9;
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x0000000Cu;
    r1 = r4;
    r0 = r8;
    r0 = ext_08305ca4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L08305f7e;
L08305ee4:
    r0 = 0xFFFFFFFFu;
L08305ee8:
    r4 = *(uint32_t *)(_frame + 1040);
    r5 = *(uint32_t *)(_frame + 1044);
    r6 = *(uint32_t *)(_frame + 1048);
    r7 = *(uint32_t *)(_frame + 1052);
    r8 = *(uint32_t *)(_frame + 1056);
    r9 = *(uint32_t *)(_frame + 1060);
    r10 = *(uint32_t *)(_frame + 1064);
    return r0;
L08305f34:
    r6 = r2;
    goto L08305eb0;
L08305f7e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = r6;
    r1 = r9;
    r0 = r8;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L08305ee4;
L08305f8c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08305fba;
L08305f92:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint32_t *)((_frame + 1036));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = r3;
    }
    goto L08305ee8;
L08305f9e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = r9;
    r0 = r8;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L08305ee4;
L08305fac:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L08305fae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = *(volatile uint32_t *)((_frame + 1036));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08305f9e;
L08305fb8:
    goto L08305f92;
L08305fba:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r4 + 0x00000019u;
    goto L08305fae;
    return r0;
}
