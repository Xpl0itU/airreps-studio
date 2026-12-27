/*
 * fn_08317658 — S865 CM4 image, flash 0x08317658, 602 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08317658  adds r1, r0, r0
 *   0x0831765a  movs r3, r7
 *   0x0831765c  movs r0, r2
 *   0x0831765e  movs r0, r0
 *   0x08317660  ands r0, r3
 *   0x08317662  movs r0, r0
 *   0x08317664  movs r1, r0
 *   0x08317666  adds r0, r0, r0
 *   0x08317668  movs r4, r7
 *   0x0831766a  lsls r0, r4, #0x1b
 *   0x0831766c  lsls r0, r0, #8
 *   0x0831766e  lsrs r6, r7, #9
 *   0x08317670  ldrb r0, [r0]
 *   0x08317672  lsls r7, r0, #4
 *   0x08317674  ldrb r3, [r7, #0x1c]
 *   0x08317676  movs r3, r1
 *   0x08317678  lsls r0, r7, #0x1d
 *   0x0831767a  subs r3, #1
 *   0x0831767c  strh r5, [r0, r6]
 *   0x0831767e  lsrs r0, r0, #0x20
 *   0x08317680  movs r0, r0
 *   0x08317682  strh r0, [r0, #0x28]
 *   0x08317684  lsls r5, r2, #1
 *   0x08317686  movs r0, r0
 *   0x08317688  asrs r1, r0, #4
 *   0x0831768a  subs r3, #0x85
 *   0x0831768c  asrs r0, r0, #0x20
 *   0x0831768e  movs r0, r0
 *   0x08317690  strh r0, [r0, #0x28]
 *   0x08317692  lsls r0, r0, #1
 *   0x08317694  lsls r0, r0, #4
 *   0x08317696  movs r0, r0
 *   0x08317698  subs r4, #0x85
 *   0x0831769a  b #0x831769e
 *   0x0831769e  strh r0, [r0, #0x28]
 *   0x083176a0  lsls r0, r0, #1
 *   0x083176a2  movs r0, r0
 *   0x083176a4  lsls r0, r0, #8
 *   0x083176a6  strh r3, [r0, r6]
 *   0x083176a8  lsrs r0, r0, #0x20
 *   0x083176aa  movs r0, r0
 *   0x083176ac  strh r0, [r0, #0x18]
 *   0x083176ae  lsls r5, r2, #1
 *   0x083176b0  movs r0, r0
 *   0x083176b2  asrs r1, r0, #4
 *   0x083176b4  subs r3, #0x83
 *   0x083176b6  asrs r0, r0, #0x20
 *   0x083176b8  movs r0, r0
 *   0x083176ba  strh r0, [r0, #0x18]
 *   0x083176bc  lsls r0, r0, #1
 *   0x083176be  lsls r0, r0, #4
 *   0x083176c0  movs r0, r0
 *   0x083176c2  lsls r3, r0, #0xa
 *   0x083176c4  b #0x83178a8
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
uint32_t fn_08317658(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08317658;
L08317658:
    { uint64_t _s = (uint64_t)(r0) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r7;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r7;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r4, 0x0000001Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsr(r7, 0x00000009u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = sh_lsl(r0, 0x00000004u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 28));
    r3 = r1;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r7, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r6)) = (uint16_t)r5;
    r0 = sh_lsr(r0, 0x00000020u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 40)) = (uint16_t)r0;
    r5 = sh_lsl(r2, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_asr(r0, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000085u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000085u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = sh_asr(r0, 0x00000020u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 40)) = (uint16_t)r0;
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000085u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000085u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0831769e;
L0831769e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 40)) = (uint16_t)r0;
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r6)) = (uint16_t)r3;
    r0 = sh_lsr(r0, 0x00000020u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint16_t)r0;
    r5 = sh_lsl(r2, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_asr(r0, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000083u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000083u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = sh_asr(r0, 0x00000020u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint16_t)r0;
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r0, 0x0000000Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L083178a8;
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
L083178a8:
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
