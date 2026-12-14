/*
 * boot_08004114 — boot-region function at 0x08004114, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (112 seeded cases (3 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 11 plan(s)); full block coverage 50/50; frame-private stack bytes differed in 112 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003110(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003ff4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a40c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a874(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08004114"), used))
uint32_t boot_08004114(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L08004114;
L08004114:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x040093B0u;
    r3 = (uint32_t)(int32_t)(*(int8_t *)(((uint8_t *)(uintptr_t)r6 + 8)));
    { uint64_t _s = (uint64_t)(r3) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L0800451c;
L08004126:
    r1 = (uint32_t)(int32_t)(*(int16_t *)(((uint8_t *)(uintptr_t)r6 + 10)));
    r4 = 0x04015000u;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L080041ee;
L08004130:
    r3 = 0x000000AFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)((_frame + 971)) = (uint8_t)r3;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r3 = *(uint8_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FDu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004168;
L08004160:
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r0 = ext_08003ff4(r0, r1, r2, r3);
    if (r0 != 0) goto L0800418c;
L08004168:
    r3 = 0x0000009Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)((_frame + 971)) = (uint8_t)r3;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Bu;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800418c:
    r2 = *(uint8_t *)((_frame + 973));
    r3 = *(uint8_t *)((_frame + 974));
    r1 = *(uint8_t *)((_frame + 972));
    *(uint16_t *)((_frame + 978)) = (uint16_t)r2;
    *(uint16_t *)((_frame + 980)) = (uint16_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 417)) = (uint8_t)r3;
    r2 = 0x04005F78u;
    r3 = *(uint16_t *)((_frame + 982));
    *(uint16_t *)((_frame + 976)) = (uint16_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415)) = (uint8_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 418)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080041bc:
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080041ea;
L080041c0:
    r7 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 17));
    r5 = r2 + 0x00000012u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080041da;
L080041cc:
    r12 = *(uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 2;
    lr_ = *(uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    { int64_t _d = (int64_t)(lr_) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r12)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080041de;
L080041d8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L080041da:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L080041cc;
L080041de:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Au;
    if (!fZ) goto L0800433e;
L080041e8:
    *(uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r1;
L080041ea:
    r1 = (uint32_t)(int32_t)(*(int16_t *)(((uint8_t *)(uintptr_t)r6 + 10)));
L080041ee:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 420)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L080045c2;
L080041f8:
    r3 = 0x04005FF0u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 424)) = (uint32_t)r3;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 * r1 + r3;
    r0 = 0x040151B4u;
    r3 = *(uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 428)) = (uint32_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 + 0x00000008u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432)) = (uint32_t)r3;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = 0x040151C4u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172)) = (uint32_t)r3;
    r2 = r3 + 0x00000008u;
    r5 = r3 + 0x00000024u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176)) = (uint32_t)r2;
    r2 = ~r5;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r2;
    r2 = 0x08000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r2;
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198)) = (uint16_t)r1;
    r2 = r3 - 0x00000010u;
L08004242:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 8;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004342;
L0800424a:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 420));
    r0 = *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 420)) + 4);
    r7 = 0x00000028u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7 * r2 + r0;
    { int64_t _d = (int64_t)(r1) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x01000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 186)) = (uint16_t)r2;
    r2 = 0x0400730Bu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint32_t)r1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 504)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 504)) + 4) = r3;
    r2 = 0x04007525u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r2;
    r2 = 0x040081ADu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516)) = (uint32_t)r2;
    r2 = 0x04008359u;
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint16_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 520)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 520)) + 4) = r3;
    r2 = 0x04007FF9u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 477)) = (uint8_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 528)) + 4) = r3;
    r2 = 0x040072C5u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544)) = (uint32_t)r2;
    r2 = 0x04007301u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548)) = (uint32_t)r2;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r2 = 0x00000004u;
    }
    if ((!fC || fZ)) {
        r2 = 0x00000003u;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 197)) = (uint8_t)r2;
    r2 = 0x000000AFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470)) = (uint8_t)r2;
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 469)) = (uint8_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 460)) = (uint8_t)r2;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 466)) = (uint8_t)r2;
    r2 = 0x00000052u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 467)) = (uint8_t)r2;
    r2 = 0x000000D8u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468)) = (uint8_t)r2;
    r2 = 0x000000B0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 462)) = (uint8_t)r2;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 463)) = (uint8_t)r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 461)) = (uint8_t)r2;
    r2 = 0x000000B9u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 478)) = (uint8_t)r2;
    r2 = 0x000000ABu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 536)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 536)) + 4) = r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552)) + 4) = r3;
    r0 = 0x040150C1u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 479)) = (uint8_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) + 4) = r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 184)) = (uint16_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    r3 = 0x0000001Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 476)) = (uint8_t)r2;
    r0 = ext_0800a874(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 193));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FDu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004318;
L08004310:
    r0 = 0x040150C1u;
    r0 = ext_08003ff4(r0, r1, r2, r3);
    if (r0 != 0) goto L08004326;
L08004318:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x040150C1u;
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r0 = ext_0800a874(r0, r1, r2, r3);
L08004326:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 193));
    { int64_t _d = (int64_t)(r3) - (0x000000C2u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C2u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004358;
L0800432e:
    if ((fC && !fZ)) goto L0800434c;
L08004330:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004524;
L08004336:
    { int64_t _d = (int64_t)(r3) - (0x00000051u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000051u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004494;
L0800433c:
    goto L0800433c;
L0800433e:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L080041bc;
L08004342:
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r1 = r0 * r3 + r1;
    goto L08004242;
L0800434c:
    { int64_t _d = (int64_t)(r3) - (0x000000C8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004494;
L08004352:
    { int64_t _d = (int64_t)(r3) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000EFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080043f2;
L08004356:
    goto L0800433c;
L08004358:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r1;
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r1;
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r1;
    r12 = 0x00000001u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000060u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r12;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x0000002Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + 15)) = (uint8_t)r1;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r1;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x0000002Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r0;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    lr_ = 0x00000005u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)lr_;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r12;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r1;
    r1 = 0x040078BDu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212)) = (uint32_t)r1;
    r1 = 0x00000300u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r1;
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r1;
    r1 = 0x040079F1u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r1;
    r1 = 0x04007B5Du;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r1;
    r1 = 0x0400816Du;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r1;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint8_t)r2;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r7 = 0x000000B1u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 22)) = (uint8_t)r7;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r7 = 0x000000C1u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23)) = (uint8_t)r7;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 24)) = (uint8_t)r0;
L080043ee:
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    goto L080044e6;
L080043f2:
    r0 = ext_08003110(r0, r1, r2, r3);
    r2 = 0x01000300u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r2;
    r2 = 0x04007949u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r2;
    r2 = 0x04007A79u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r2;
    r2 = 0x040080F9u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000038u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 23)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000048u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000078u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000078u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 21)) = (uint8_t)r1;
    if (!fZ) goto L08004574;
L08004438:
    goto L0800433c;
L08004494:
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r0 = ext_08003110(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3)) = (uint8_t)r3;
    r3 = 0x01000300u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r3;
    r3 = 0x0000001Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r3;
    r3 = 0x04007949u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r3;
    r3 = 0x04007A79u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r3;
    r3 = 0x040080F9u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r1;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23)) = (uint8_t)r3;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x00000042u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint8_t)r0;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x00000048u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 21)) = (uint8_t)r0;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint8_t)r3;
L080044e6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x040151E8u;
    r10 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000000u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432));
    r7 = r8;
    r9 = r8;
    r11 = 0x00000001u;
L08004504:
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004578;
L08004508:
    r3 = 0x040151F8u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r5;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 232)) + 4) = r4;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 356)) = (uint8_t)r5;
    r0 = ext_08003174(r0, r1, r2, r3);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r5;
L0800451c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800451e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004524:
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r0 = ext_08003110(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x01000300u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3)) = (uint8_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r2;
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r2;
    r2 = 0x04007949u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r2;
    r2 = 0x04007A79u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r2;
    r2 = 0x040080F9u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000038u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 23)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000048u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 21)) = (uint8_t)r1;
L08004574:
    r2 = 0x0000003Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080043ee;
L08004578:
    r0 = r9;
    r0 = ext_08003fc4(r0, r1, r2, r3);
    r2 = sh_lsl(r7, 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r5 + sh_lsl(r7, 3u);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800459a;
L0800458a:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r7 << 3))) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4)) = (uint32_t)r11;
L08004592:
    r9 = r9 + r0;
    r8 = r8 + 0x00000001u;
    goto L08004504;
L0800459a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r7 << 3)));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080045ae;
L080045a2:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4)) = (uint32_t)r3;
    goto L08004592;
L080045ae:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004508;
L080045b4:
    r3 = r2 + 0x00000008u;
    { uint64_t _s = (uint64_t)(r5) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r11;
    goto L08004592;
L080045c2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800451e;
    return r0;
}
