/*
 * fn_0831780e — S865 CM4 image, flash 0x0831780E, 164 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0831780e  str r0, [r0, #0x10]
 *   0x08317810  strb r0, [r6, #1]
 *   0x08317812  strb r7, [r3, #0x19]
 *   0x08317814  lsls r0, r6, #1
 *   0x08317816  strb r6, [r6, #1]
 *   0x08317818  str r7, [r3, #0x14]
 *   0x0831781a  strb r7, [r6, #0xd]
 *   0x0831781c  strb r7, [r3, #0x11]
 *   0x0831781e  ldr r1, [r5, #0x54]
 *   0x08317820  strb r5, [r4, #9]
 *   0x08317822  movs r0, r0
 *   0x08317824  ldrb r1, [r5]
 *   0x08317826  lsrs r5, r4, #0x20
 *   0x08317828  strb r5, [r7, #0x1e]
 *   0x0831782a  lsrs r5, r4, #0x20
 *   0x0831782c  strb r5, [r0, #0x14]
 *   0x0831782e  lsrs r5, r4, #0x20
 *   0x08317830  strb r1, [r1, #0x15]
 *   0x08317832  lsrs r5, r4, #0x20
 *   0x08317834  strb r1, [r0, #0x13]
 *   0x08317836  lsrs r5, r4, #0x20
 *   0x08317838  ldr r6, [pc, #0x16c]
 *   0x0831783a  strb r5, [r4, #0x1d]
 *   0x0831783c  ldr r4, [r6, #0x74]
 *   0x0831783e  ldrb r6, [r5, r5]
 *   0x08317840  str r3, [r3, r1]
 *   0x08317842  ldr r2, [r6, #0x74]
 *   0x08317844  ldr r6, [r4, #0x14]
 *   0x08317846  str r4, [r5, #0x54]
 *   0x08317848  ldr r6, [pc, #0x174]
 *   0x0831784a  strb r5, [r4, #0x1d]
 *   0x0831784c  ldr r4, [r6, #0x74]
 *   0x0831784e  movs r0, #0x6e
 *   0x08317850  str r4, [r4, #0x14]
 *   0x08317852  str r4, [r6, #0x14]
 *   0x08317854  str r0, [r4, #0x40]
 *   0x08317856  ldr r5, [r6, #0x54]
 *   0x08317858  lsls r0, r6, #1
 *   0x0831785a  lsls r6, r0, #0x1c
 *   0x0831785c  lsrs r5, r1, #0xc
 *   0x0831785e  lsls r6, r1, #0x14
 *   0x08317860  lsls r1, r1, #0xc
 *   0x08317862  lsrs r4, r1, #8
 *   0x08317864  movs r7, r1
 *   0x08317866  strb r2, [r4, #0x11]
 *   0x08317868  ldr r6, [pc, #0x17c]
 *   0x0831786a  strb r5, [r4, #0x1d]
 *   0x0831786c  ldr r4, [r6, #0x74]
 *   0x0831786e  str r6, [r5, r1]
 *   0x08317870  ldr r2, [r6, #0x74]
 *   0x08317872  ldr r6, [r4, #0x14]
 *   0x08317874  str r4, [r5, #0x54]
 *   0x08317876  add r7, fp
 *   0x08317878  ldr r5, [r6, #0x54]
 *   0x0831787a  add r0, lr
 *   0x0831787c  strb r1, [r4, #0x11]
 *   0x0831787e  lsls r1, r4, #1
 *   0x08317880  ldr r1, [r0, #0x14]
 *   0x08317882  str r2, [r6, r1]
 *   0x08317884  str r7, [r5, #0x44]
 *   0x08317886  movs r0, #0x73
 *   0x08317888  strb r0, [r2, #9]
 *   0x0831788a  lsls r7, r5, #1
 *   0x0831788c  str r3, [r4, #0x34]
 *   0x0831788e  strb r0, [r4, #0x14]
 *   0x08317890  strb r4, [r5, #0x11]
 *   0x08317892  ldr r1, [r5, #0x54]
 *   0x08317894  strb r1, [r4, #0x11]
 *   0x08317896  lsls r5, r4, #1
 *   0x08317898  strb r1, [r0, #1]
 *   0x0831789a  ldr r0, [r6, #0x44]
 *   0x0831789c  movs r0, #0x65
 *   0x0831789e  ldr r1, [r1, #0x64]
 *   0x083178a0  cmp r6, #0x63
 *   0x083178a2  adds r5, #0
 *   0x083178a4  adds r4, #0x32
 *   0x083178a6  subs r1, #0x38
 *   0x083178a8  adds r2, #0x31
 *   0x083178aa  b #0x83178ae
 *   0x083178ae  bvc #0x831789a
 *   0x083178b0  adr r6, #0x2e4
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
uint32_t fn_0831780e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0831780e;
L0831780e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 25)) = (uint8_t)r7;
    r0 = sh_lsl(r6, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 84));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r5;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 = sh_lsr(r4, 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 30)) = (uint8_t)r5;
    r5 = sh_lsr(r4, 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint8_t)r5;
    r5 = sh_lsr(r4, 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 21)) = (uint8_t)r1;
    r5 = sh_lsr(r4, 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 19)) = (uint8_t)r1;
    r5 = sh_lsr(r4, 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = 0x6564696Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r5;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 84)) = (uint32_t)r4;
    r6 = 0x76657270u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r5;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    r0 = 0x0000006Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r0;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84));
    r0 = sh_lsl(r6, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsl(r0, 0x0000001Cu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = sh_lsr(r1, 0x0000000Cu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsl(r1, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r1, 0x0000000Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = sh_lsr(r1, 0x00000008u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r1;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r2;
    r6 = 0x69746170u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r5;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r1)) = (uint32_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 84)) = (uint32_t)r4;
    r7 = r7 + r11;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84));
    r0 = r0 + lr_;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r1;
    r1 = sh_lsl(r4, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r1)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r7;
    r0 = 0x00000073u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r0;
    r7 = sh_lsl(r5, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 84));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r1;
    r5 = sh_lsl(r4, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r1;
L0831789a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 68));
    r0 = 0x00000065u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 100));
    { int64_t _d = (int64_t)(r6) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000063u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000032u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000032u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000038u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000031u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000031u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L083178ae;
L083178ae:
    if (!fV) goto L0831789a;
L083178b0:
    r6 = 0x08317b98u;
    return r0;
}
