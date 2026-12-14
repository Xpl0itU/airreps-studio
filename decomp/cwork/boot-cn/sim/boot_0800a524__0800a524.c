/*
 * boot_0800a524 — boot region, flash 0x0800A524, 160 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800a524  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0800a528  and r4, r1, #7
 *   0x0800a52c  add.w r7, r0, r4, lsl #4
 *   0x0800a530  movs r5, #1
 *   0x0800a532  ldr r3, [r7, #0x2c]
 *   0x0800a534  lsl.w r8, r5, r4
 *   0x0800a538  ldr r4, [pc, #0x84]
 *   0x0800a53a  cmp.w r3, #-1
 *   0x0800a53e  ldr.w r5, [r4, #0x188]
 *   0x0800a542  mov r6, r0
 *   0x0800a544  mov r2, r1
 *   0x0800a546  beq #0x800a5ac
 *   0x0800a548  cmp r1, r3
 *   0x0800a54a  beq #0x800a59a
 *   0x0800a54c  ldr r3, [r7, #0x34]
 *   0x0800a54e  cmp.w r3, #-1
 *   0x0800a552  beq #0x800a58e
 *   0x0800a554  cmp r1, r3
 *   0x0800a556  beq #0x800a574
 *   0x0800a558  ldr.w r3, [r4, #0x18c]
 *   0x0800a55c  tst.w r5, r8
 *   0x0800a560  add.w r3, r3, #1
 *   0x0800a564  str.w r3, [r4, #0x18c]
 *   0x0800a568  beq #0x800a5b6
 *   0x0800a56a  str r2, [r7, #0x34]
 *   0x0800a56c  bl #0x800a4fa
 *   0x0800a570  str r0, [r7, #0x38]
 *   0x0800a572  b #0x800a580
 *   0x0800a574  ldr.w r3, [r4, #0x190]
 *   0x0800a578  ldr r0, [r7, #0x38]
 *   0x0800a57a  adds r3, #1
 *   0x0800a57c  str.w r3, [r4, #0x190]
 *   0x0800a580  bic.w r5, r5, r8
 *   0x0800a584  str.w r5, [r4, #0x188]
 *   0x0800a588  str r0, [r6, #0x18]
 *   0x0800a58a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0800a58e  ldr.w r3, [r4, #0x18c]
 *   0x0800a592  adds r3, #1
 *   0x0800a594  str.w r3, [r4, #0x18c]
 *   0x0800a598  b #0x800a56a
 *   0x0800a59a  ldr.w r3, [r4, #0x190]
 *   0x0800a59e  ldr r0, [r7, #0x30]
 *   0x0800a5a0  adds r3, #1
 *   0x0800a5a2  str.w r3, [r4, #0x190]
 *   0x0800a5a6  orr.w r5, r8, r5
 *   0x0800a5aa  b #0x800a584
 *   0x0800a5ac  ldr.w r3, [r4, #0x18c]
 *   0x0800a5b0  adds r3, #1
 *   0x0800a5b2  str.w r3, [r4, #0x18c]
 *   0x0800a5b6  str r2, [r7, #0x2c]
 *   0x0800a5b8  bl #0x800a4fa
 *   0x0800a5bc  str r0, [r7, #0x30]
 *   0x0800a5be  b #0x800a5a6
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a4fa(uint32_t, uint32_t, uint32_t, uint32_t);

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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_0800a524"), used))
uint32_t boot_0800a524(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800a524;
L0800a524:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = (r1 & 0x00000007u);
    r7 = r0 + sh_lsl(r4, 4u);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44));
    r8 = sh_lsl(r5, r4);
    r4 = 0x04015000u;
    { int64_t _d = (int64_t)(r3) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0xFFFFFFFFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 392));
    r6 = r0;
    r2 = r1;
    if (fZ) goto L0800a5ac;
L0800a548:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800a59a;
L0800a54c:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52));
    { int64_t _d = (int64_t)(r3) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0xFFFFFFFFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800a58e;
L0800a554:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800a574;
L0800a558:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    _res = (r5 & r8);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + 0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396)) = (uint32_t)r3;
    if (fZ) goto L0800a5b6;
L0800a56a:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52)) = (uint32_t)r2;
    r0 = ext_0800a4fa(r0, r1, r2, r3);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56)) = (uint32_t)r0;
    goto L0800a580;
L0800a574:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400)) = (uint32_t)r3;
L0800a580:
    r5 = (r5 & ~r8);
L0800a584:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 392)) = (uint32_t)r5;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r0;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800a58e:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396)) = (uint32_t)r3;
    goto L0800a56a;
L0800a59a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400)) = (uint32_t)r3;
L0800a5a6:
    r5 = (r8 | r5);
    goto L0800a584;
L0800a5ac:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396)) = (uint32_t)r3;
L0800a5b6:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44)) = (uint32_t)r2;
    r0 = ext_0800a4fa(r0, r1, r2, r3);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r0;
    goto L0800a5a6;
    return r0;
}
