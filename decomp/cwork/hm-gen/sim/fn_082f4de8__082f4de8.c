/*
 * fn_082f4de8 — S865 CM4 image, flash 0x082F4DE8, 174 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082f4de8  push {r3, r4, r5, r6, r7, lr}
 *   0x082f4dea  mov r2, r0
 *   0x082f4dec  cmp r1, #0xe
 *   0x082f4dee  bhi #0x82f4e60
 *   0x082f4df0  lsrs r3, r0, #0x13
 *   0x082f4df2  and r5, r3, #3
 *   0x082f4df6  ubfx r4, r0, #0x11, #2
 *   0x082f4dfa  ands r0, r3, #1
 *   0x082f4dfe  bne #0x82f4e0a
 *   0x082f4e00  cmp r4, #2
 *   0x082f4e02  beq #0x82f4e6c
 *   0x082f4e04  cmp r4, #1
 *   0x082f4e06  bne #0x82f4e94
 *   0x082f4e08  b #0x82f4e74
 *   0x082f4e0a  cmp r5, #3
 *   0x082f4e0c  bne #0x82f4e64
 *   0x082f4e0e  cmp r4, #2
 *   0x082f4e10  beq #0x82f4e7c
 *   0x082f4e12  cmp r4, #1
 *   0x082f4e14  beq #0x82f4e84
 *   0x082f4e16  movs r0, #0
 *   0x082f4e18  pop {r3, r4, r5, r6, r7, pc}
 *   0x082f4e1a  ldr r2, [pc, #0x7c]
 *   0x082f4e1c  ldr.w r2, [r2, r0, lsl #2]
 *   0x082f4e20  cmp r5, #2
 *   0x082f4e22  bne #0x82f4e28
 *   0x082f4e24  lsrs r2, r2, #1
 *   0x082f4e26  b #0x82f4e2c
 *   0x082f4e28  cbnz r5, #0x82f4e2c
 *   0x082f4e2a  lsrs r2, r2, #2
 *   0x082f4e2c  ldrb r3, [r7, r1]
 *   0x082f4e2e  umull r6, r7, r6, r3
 *   0x082f4e32  lsls r1, r7, #2
 *   0x082f4e34  orr.w r1, r1, r6, lsr #30
 *   0x082f4e38  lsls r0, r6, #2
 *   0x082f4e3a  lsl.w ip, r1, #5
 *   0x082f4e3e  orr.w r5, ip, r0, lsr #27
 *   0x082f4e42  lsls r4, r0, #5
 *   0x082f4e44  subs r0, r4, r0
 *   0x082f4e46  sbc.w r1, r5, r1
 *   0x082f4e4a  adds r5, r6, r0
 *   0x082f4e4c  adc.w r4, r7, r1
 *   0x082f4e50  lsls r6, r4, #3
 *   0x082f4e52  orr.w r1, r6, r5, lsr #29
 *   0x082f4e56  lsls r0, r5, #3
 *   0x082f4e58  movs r3, #0
 *   0x082f4e5a  bl #0x81cad98
 *   0x082f4e5e  pop {r3, r4, r5, r6, r7, pc}
 *   0x082f4e60  movs r0, #0
 *   0x082f4e62  pop {r3, r4, r5, r6, r7, pc}
 *   0x082f4e64  movs r0, #0
 *   0x082f4e66  pop {r3, r4, r5, r6, r7, pc}
 *   0x082f4e68  movs r0, #0
 *   0x082f4e6a  pop {r3, r4, r5, r6, r7, pc}
 *   0x082f4e6c  mov.w r6, #0x480
 *   0x082f4e70  ldr r7, [pc, #0x28]
 *   0x082f4e72  b #0x82f4e8a
 *   0x082f4e74  mov.w r6, #0x240
 *   0x082f4e78  ldr r7, [pc, #0x20]
 *   0x082f4e7a  b #0x82f4e8a
 *   0x082f4e7c  mov.w r6, #0x480
 *   0x082f4e80  ldr r7, [pc, #0x1c]
 *   0x082f4e82  b #0x82f4e8a
 *   0x082f4e84  mov.w r6, #0x480
 *   0x082f4e88  ldr r7, [pc, #0x18]
 *   0x082f4e8a  ubfx r0, r2, #0xa, #2
 *   0x082f4e8e  cmp r0, #2
 *   0x082f4e90  bls #0x82f4e1a
 *   0x082f4e92  b #0x82f4e68
 *   0x082f4e94  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cad98(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082f4de8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f4de8;
L082f4de8:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r0;
    { int64_t _d = (int64_t)(r1) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082f4e60;
L082f4df0:
    r3 = sh_lsr(r0, 0x00000013u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = (r3 & 0x00000003u);
    r4 = (r0 >> 17) & 0x00000003u;
    r0 = (r3 & 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4e0a;
L082f4e00:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4e6c;
L082f4e04:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4e94;
L082f4e08:
    goto L082f4e74;
L082f4e0a:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4e64;
L082f4e0e:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4e7c;
L082f4e12:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4e84;
L082f4e16:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4e1a:
    r2 = 0x0833443Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r0 << 2)));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4e28;
L082f4e24:
    r2 = sh_lsr(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L082f4e2c;
L082f4e28:
    if (r5 != 0) goto L082f4e2c;
L082f4e2a:
    r2 = sh_lsr(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082f4e2c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r1));
    { uint64_t _p = (uint64_t)r6 * (uint64_t)r3; r6 = (uint32_t)_p; r7 = (uint32_t)(_p >> 32); }
    r1 = sh_lsl(r7, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 | sh_lsr(r6, 30u));
    r0 = sh_lsl(r6, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r1 << (0x00000005u & 0xFFu);
    r5 = (r12 | sh_lsr(r0, 27u));
    r4 = sh_lsl(r0, 0x00000005u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r5) - (r1) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    { uint64_t _s = (uint64_t)(r6) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r7) + (r1) + fC;
      _res = (uint32_t)_s; }
    r4 = _res;
    r6 = sh_lsl(r4, 0x00000003u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r6 | sh_lsr(r5, 29u));
    r0 = sh_lsl(r5, 0x00000003u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cad98(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4e60:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4e64:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4e68:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4e6c:
    r6 = 0x00000480u;
    r7 = 0x08334448u;
    goto L082f4e8a;
L082f4e74:
    r6 = 0x00000240u;
    r7 = 0x08334448u;
    goto L082f4e8a;
L082f4e7c:
    r6 = 0x00000480u;
    r7 = 0x08334458u;
    goto L082f4e8a;
L082f4e84:
    r6 = 0x00000480u;
    r7 = 0x08334468u;
L082f4e8a:
    r0 = (r2 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082f4e1a;
L082f4e92:
    goto L082f4e68;
L082f4e94:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
