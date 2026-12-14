/*
 * boot_08004c88 — boot region, flash 0x08004C88, 88 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08004c88  push {r3, r4, r5, r6, r7, lr}
 *   0x08004c8a  ldr r3, [pc, #0x4c]
 *   0x08004c8c  ldr r4, [r3, #4]
 *   0x08004c8e  ldr r6, [r3, #8]
 *   0x08004c90  subs r4, #1
 *   0x08004c92  movs r5, #0
 *   0x08004c94  cmp r5, r4
 *   0x08004c96  bhi #0x8004cba
 *   0x08004c98  subs r3, r4, r5
 *   0x08004c9a  add.w r3, r5, r3, lsr #1
 *   0x08004c9e  add.w ip, r6, r3, lsl #3
 *   0x08004ca2  ldr.w r7, [r6, r3, lsl #3]
 *   0x08004ca6  cmp r7, r0
 *   0x08004ca8  bne #0x8004cca
 *   0x08004caa  ldr.w r4, [ip, #4]
 *   0x08004cae  str r4, [r1]
 *   0x08004cb0  str r3, [r2]
 *   0x08004cb2  ldr.w r3, [ip, #4]
 *   0x08004cb6  adds r3, #1
 *   0x08004cb8  bne #0x8004cd4
 *   0x08004cba  mov r2, r0
 *   0x08004cbc  ldr r1, [pc, #0x1c]
 *   0x08004cbe  movs r0, #4
 *   0x08004cc0  bl #0x80045e0
 *   0x08004cc4  mvn r0, #2
 *   0x08004cc8  pop {r3, r4, r5, r6, r7, pc}
 *   0x08004cca  ite hi
 *   0x08004ccc  add.w r4, r3, #-1
 *   0x08004cd0  adds r5, r3, #1
 *   0x08004cd2  b #0x8004c94
 *   0x08004cd4  movs r0, #0
 *   0x08004cd6  b #0x8004cc8
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08004c88"), used))
uint32_t boot_08004c88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004c88;
L08004c88:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x04021A74u;
    r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08004c94:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004cba;
L08004c98:
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r5 + sh_lsr(r3, 1u);
    r12 = r6 + sh_lsl(r3, 3u);
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r3 << 3)));
    { int64_t _d = (int64_t)(r7) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r0)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004cca;
L08004caa:
    r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r4;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L08004cd4;
L08004cba:
    r2 = r0;
    r1 = 0x04006255u;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = ~0x00000002u;
L08004cc8:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004cca:
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        r4 = r3 + 0xFFFFFFFFu;
    }
    if ((!_itfC || _itfZ)) {
        { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r5 = _res;
    }
    goto L08004c94;
L08004cd4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004cc8;
    return r0;
}
