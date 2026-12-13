/*
 * func_082339f8 — S865 CM4 image, flash 0x082339F8, 84 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082339f8  push {r4, r5, r6, r7, lr}
 *   0x082339fa  movs r6, #0
 *   0x082339fc  mov r7, r6
 *   0x082339fe  cmp r7, r1
 *   0x08233a00  bne #0x8233a06
 *   0x08233a02  movs r0, #1
 *   0x08233a04  pop {r4, r5, r6, r7, pc}
 *   0x08233a06  ldrb r5, [r0, r7]
 *   0x08233a08  sub.w r4, r5, #0x30
 *   0x08233a0c  uxtb r3, r4
 *   0x08233a0e  cmp r3, #9
 *   0x08233a10  bls #0x8233a1e
 *   0x08233a12  sub.w r3, r5, #0x61
 *   0x08233a16  cmp r3, #5
 *   0x08233a18  bhi #0x8233a3a
 *   0x08233a1a  subs r5, #0x57
 *   0x08233a1c  uxtb r3, r5
 *   0x08233a1e  lsls r4, r7, #0x1f
 *   0x08233a20  ittte mi
 *   0x08233a22  add.w r4, r7, #-1
 *   0x08233a26  lsrs r4, r4, #1
 *   0x08233a28  adds r3, r3, r6
 *   0x08233a2a  add.w r3, r6, r3, lsl #4
 *   0x08233a2e  itet mi
 *   0x08233a30  strb r3, [r2, r4]
 *   0x08233a32  uxtb r6, r3
 *   0x08233a34  movs r6, #0
 *   0x08233a36  adds r7, #1
 *   0x08233a38  b #0x82339fe
 *   0x08233a3a  sub.w r3, r5, #0x41
 *   0x08233a3e  cmp r3, #5
 *   0x08233a40  bhi #0x8233a46
 *   0x08233a42  subs r5, #0x37
 *   0x08233a44  b #0x8233a1c
 *   0x08233a46  mov.w r0, #-1
 *   0x08233a4a  b #0x8233a04
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>


static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_082339f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    goto L082339f8;
L082339f8:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6;
L082339fe:
    { int64_t _d = (int64_t)(r7) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r1)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08233a06;
L08233a02:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08233a04:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08233a06:
    r5 = *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + r7));
    r4 = r5 - 0x00000030u;
    r3 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08233a1e;
L08233a12:
    r3 = r5 - 0x00000061u;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08233a3a;
L08233a1a:
    { int64_t _d = (int64_t)(r5) - (0x00000057u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000057u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L08233a1c:
    r3 = r5 & 0xFFu;
L08233a1e:
    r4 = sh_lsl(r7, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfN) {
        r4 = r7 + 0xFFFFFFFFu;
    }
    if (_itfN) {
        r4 = sh_lsr(r4, 0x00000001u);
        _res = r4;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (_itfN) {
        { uint64_t _s = (uint64_t)(r3) + (r6);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r3) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r3 = _res;
    }
    if (!_itfN) {
        r3 = r6 + sh_lsl(r3, 4u);
    }
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + r4)) = (uint8_t)r3;
    }
    if (!_itfN) {
        r6 = r3 & 0xFFu;
    }
    if (_itfN) {
        r6 = 0x00000000u;
        _res = r6;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082339fe;
L08233a3a:
    r3 = r5 - 0x00000041u;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08233a46;
L08233a42:
    { int64_t _d = (int64_t)(r5) - (0x00000037u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000037u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08233a1c;
L08233a46:
    r0 = 0xFFFFFFFFu;
    goto L08233a04;
    return r0;
}
