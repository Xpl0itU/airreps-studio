/*
 * fn_082c8dce — S865 CM4 image, flash 0x082C8DCE, 516 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082c8dce  cmp r5, #0x40
 *   0x082c8dd0  bne #0x82c8e06
 *   0x082c8dd2  b #0x82c8db6
 *   0x082c8dd4  cmp r5, #0x1d
 *   0x082c8dd6  beq.w #0x82c8ee4
 *   0x082c8dda  cmp r5, #0x2c
 *   0x082c8ddc  bne #0x82c8dce
 *   0x082c8dde  mov r1, r5
 *   0x082c8de0  movs r0, #0x11
 *   0x082c8de2  bl #0x82abd32
 *   0x082c8de6  mov r7, r0
 *   0x082c8de8  cbnz r0, #0x82c8dee
 *   0x082c8dea  movs r0, #0
 *   0x082c8dec  pop {r3, r4, r5, r6, r7, pc}
 *   0x082c8dee  ldrh r0, [r0]
 *   0x082c8df0  add r0, r7
 *   0x082c8df2  movs r2, #6
 *   0x082c8df4  strb r6, [r0, #2]
 *   0x082c8df6  adds r1, r4, r2
 *   0x082c8df8  adds r0, #5
 *   0x082c8dfa  bl #0x8309de0
 *   0x082c8dfe  mov r1, r4
 *   0x082c8e00  mov r0, r7
 *   0x082c8e02  bl #0x82bba60
 *   0x082c8e06  add.w r3, r4, r5, lsr #3
 *   0x082c8e0a  and r2, r5, #7
 *   0x082c8e0e  ldrb.w r3, [r3, #0x31c]
 *   0x082c8e12  asrs r3, r2
 *   0x082c8e14  adds r5, #1
 *   0x082c8e16  lsls r2, r3, #0x1f
 *   0x082c8e18  uxtb r5, r5
 *   0x082c8e1a  bpl #0x82c8dce
 *   0x082c8e1c  cmp r5, #0x14
 *   0x082c8e1e  bhi #0x82c8dd4
 *   0x082c8e20  cmp r5, #5
 *   0x082c8e22  bls #0x82c8dce
 *   0x082c8e24  subs r3, r5, #6
 *   0x082c8e26  cmp r3, #0xe
 *   0x082c8e28  bhi #0x82c8dce
 *   0x082c8e2a  adr r2, #4
 *   0x082c8e2c  ldr.w pc, [r2, r3, lsl #2]
 *   0x082c8e6c  mov r1, r5
 *   0x082c8e6e  movs r0, #6
 *   0x082c8e70  bl #0x82abd32
 *   0x082c8e74  mov r3, r0
 *   0x082c8e76  cmp r0, #0
 *   0x082c8e78  beq #0x82c8dea
 *   0x082c8e7a  ldrh r2, [r0]
 *   0x082c8e7c  add r3, r2
 *   0x082c8e7e  strb r6, [r3, #2]
 *   0x082c8e80  ldr.w r2, [r4, #0x2a8]
 *   0x082c8e84  ldrh r2, [r2]
 *   0x082c8e86  strh.w r2, [r3, #3]
 *   0x082c8e8a  movs r2, #0
 *   0x082c8e8c  strb r2, [r3, #5]
 *   0x082c8e8e  mov r1, r4
 *   0x082c8e90  b #0x82c8eb8
 *   0x082c8e92  mov r1, r5
 *   0x082c8e94  movs r0, #8
 *   0x082c8e96  bl #0x82abd32
 *   0x082c8e9a  mov r7, r0
 *   0x082c8e9c  cmp r0, #0
 *   0x082c8e9e  beq #0x82c8dea
 *   0x082c8ea0  ldrh r0, [r0]
 *   0x082c8ea2  add r0, r7
 *   0x082c8ea4  strb r6, [r0, #2]
 *   0x082c8ea6  ldrb r3, [r4, #5]
 *   0x082c8ea8  strb r3, [r0, #9]
 *   0x082c8eaa  movs r2, #6
 *   0x082c8eac  adds r1, r4, r2
 *   0x082c8eae  adds r0, #3
 *   0x082c8eb0  bl #0x8309de0
 *   0x082c8eb4  mov r1, r4
 *   0x082c8eb6  mov r0, r7
 *   0x082c8eb8  bl #0x82bba60
 *   0x082c8ebc  b #0x82c8dce
 *   0x082c8ebe  mov r1, r5
 *   0x082c8ec0  movs r0, #3
 *   0x082c8ec2  bl #0x82abd32
 *   0x082c8ec6  mov r3, r0
 *   0x082c8ec8  cmp r0, #0
 *   0x082c8eca  beq #0x82c8dea
 *   0x082c8ecc  ldrh r2, [r0]
 *   0x082c8ece  add r3, r2
 *   0x082c8ed0  strb r6, [r3, #2]
 *   0x082c8ed2  ldr.w r2, [r4, #0x2a8]
 *   0x082c8ed6  ldrh r2, [r2]
 *   0x082c8ed8  strh.w r2, [r3, #3]
 *   0x082c8edc  b #0x82c8e8e
 *   0x082c8ede  mov r1, r5
 *   0x082c8ee0  movs r0, #4
 *   0x082c8ee2  b #0x82c8ec2
 *   0x082c8ee4  mov r1, r5
 *   0x082c8ee6  movs r0, #5
 *   0x082c8ee8  bl #0x82abd32
 *   0x082c8eec  mov r3, r0
 *   0x082c8eee  cmp r0, #0
 *   0x082c8ef0  beq.w #0x82c8dea
 *   0x082c8ef4  ldrh r2, [r0]
 *   0x082c8ef6  add r3, r2
 *   0x082c8ef8  mov r1, r4
 *   0x082c8efa  strb r6, [r3, #2]
 *   0x082c8efc  ldr.w r2, [r4, #0x2a8]
 *   0x082c8f00  ldrh r2, [r2]
 *   0x082c8f02  strh.w r2, [r3, #3]
 *   0x082c8f06  b #0x82c8e02
 *   0x082c8f08  mov r1, r5
 *   0x082c8f0a  movs r0, #0xff
 *   0x082c8f0c  bl #0x82abd32
 *   0x082c8f10  mov r7, r0
 *   0x082c8f12  cmp r0, #0
 *   0x082c8f14  beq.w #0x82c8dea
 *   0x082c8f18  ldrh r0, [r0]
 *   0x082c8f1a  add r0, r7
 *   0x082c8f1c  strb r6, [r0, #2]
 *   0x082c8f1e  b #0x82c8eaa
 *   0x082c8f20  mov r1, r5
 *   0x082c8f22  movs r0, #8
 *   0x082c8f24  b #0x82c8ec2
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abd32(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082c8dce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c8dce;
L082c8dce:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c8e06;
L082c8dd2:
    return r0;
L082c8dd4:
    { int64_t _d = (int64_t)(r5) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8ee4;
L082c8dda:
    { int64_t _d = (int64_t)(r5) - (0x0000002Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Cu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c8dce;
L082c8dde:
    r1 = r5;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd32(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082c8dee;
L082c8dea:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    r6 = *(uint32_t *)(_frame + 1036);
    r7 = *(uint32_t *)(_frame + 1040);
    return r0;
L082c8dee:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = r0 + r7;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r6;
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4;
    r0 = r7;
L082c8e02:
    r0 = ext_082bba60(r0, r1, r2, r3);
L082c8e06:
    r3 = r4 + sh_lsr(r5, 3u);
    r2 = (r5 & 0x00000007u);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 796));
    r3 = sh_asr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r5 & 0xFFu;
    if (!fN) goto L082c8dce;
L082c8e1c:
    { int64_t _d = (int64_t)(r5) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000014u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c8dd4;
L082c8e20:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082c8dce;
L082c8e24:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c8dce;
L082c8e2a:
    r2 = 0x082c8e30u;
    switch (r3) {
    case 0: goto L082c8ebe;
    case 1: goto L082c8f08;
    case 2: goto L082c8ede;
    case 3: goto L082c8dce;
    case 4: goto L082c8dce;
    case 5: goto L082c8dce;
    case 6: goto L082c8f20;
    case 7: goto L082c8dce;
    case 8: goto L082c8dce;
    case 9: goto L082c8dce;
    case 10: goto L082c8dce;
    case 11: goto L082c8dce;
    case 12: goto L082c8e92;
    case 13: goto L082c8dce;
    case 14: goto L082c8e6c;
    default: return r0; }
L082c8e6c:
    r1 = r5;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd32(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8dea;
L082c8e7a:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 680));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
L082c8e8e:
    r1 = r4;
    goto L082c8eb8;
L082c8e92:
    r1 = r5;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd32(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8dea;
L082c8ea0:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = r0 + r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r3;
L082c8eaa:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4;
    r0 = r7;
L082c8eb8:
    r0 = ext_082bba60(r0, r1, r2, r3);
    goto L082c8dce;
L082c8ebe:
    r1 = r5;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c8ec2:
    r0 = ext_082abd32(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8dea;
L082c8ecc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 680));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    goto L082c8e8e;
L082c8ede:
    r1 = r5;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8ec2;
L082c8ee4:
    r1 = r5;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd32(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8dea;
L082c8ef4:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    r1 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 680));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    goto L082c8e02;
L082c8f08:
    r1 = r5;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd32(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8dea;
L082c8f18:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = r0 + r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r6;
    goto L082c8eaa;
L082c8f20:
    r1 = r5;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8ec2;
    return r0;
}
