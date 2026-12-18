/*
 * app_fn_082327bc -- S865 stock function at 0x082327bc.
 *
 * C conversion (Task EY, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke 42 compared, zero failures (38 prior bespoke cases + 4 hand clones); block coverage 145/145.
 * The record sat at 138/145 through Task EX (its named ceiling was the callee-treatment shortfall class; the EX CQ-translation fix had already moved it 125 -> 138). The seven residual blocks are two global-state gates, closed by hand clones in verify_ej.py (HAND 0x082327bc): block 0x08232cba branches to 0x08232ccc when the state word [0x0425b380+0x21c] is 1, but the only corpus case reaching cba overwrites that word with a callee return on its path -- a clone with the word poked to 1 reaches ccc; the tail switch at 0x08232f16 on the state word [0x14235518] (values 0/1/2 selecting the f28/f30/f4c arms) is reached when the ext_081cb170 call at 0x08232e48 returns nonzero and the call at 0x08232f0e returns 0 -- CQ clones with occurrence 9 set to 1, occurrence 10 set to 0, and the switch word poked to 0, 1 and 2 cover the switch and all three arms.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df5cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08232590(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082325c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309870(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a160(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_082327bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082327bc;
L082327bc:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000408u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r6;
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232f6c;
L082327d8:
    r2 = 0x00000408u;
    r1 = r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08232590(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232820;
L082327f2:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082327fc;
L082327f6:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232f64;
L082327fc:
    r0 = r4;
    r0 = ext_082325c0(r0, r1, r2, r3);
L08232802:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
L0823280c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r3 | 0x00000040u);
L08232814:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
L08232818:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    goto L0823284e;
L08232820:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x08312F96u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = r0 + r3;
    r0 = ext_08306578(r0, r1, r2, r3);
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r1 = 0x08313BE6u;
    r5 = r0;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082328d6;
L08232842:
    r6 = 0x14235518u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r5 == 0) goto L0823285c;
L08232848:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082328b6;
L0823284e:
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08232856:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823285c:
    r2 = 0x1423551Cu;
    r1 = 0x083144FEu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r5;
    r2 = 0x14235514u;
    r0 = 0x08232601u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r3 = 0x14235520u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000200u;
    r3 = r5;
    r0 = ext_0830a160(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000400u;
    if (!fZ) goto L08232890;
L08232886:
    r1 = 0x08314502u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    goto L08232802;
L08232890:
    r1 = 0x08314565u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r3 = (r3 | 0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
L082328ae:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    goto L08232f48;
L082328b6:
    r1 = 0x083145A6u;
    r2 = 0x00000400u;
L082328bc:
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r3 = (r3 | 0x00000080u);
    goto L08232814;
L082328d6:
    r1 = 0x0831460Fu;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823296c;
L082328e4:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823284e;
L082328f2:
    r1 = r0;
    r0 = 0x0830FD27u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L0823291c;
L082328fe:
    r3 = 0x1422F680u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08309ea0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r7;
    r2 = r0;
    r3 = r7;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
L08232910:
    r0 = ext_08309850(r0, r1, r2, r3);
L08232914:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r3;
    goto L0823280c;
L0823291c:
    r0 = 0x08314DD9u;
    r1 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L08232934;
L08232928:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r2 = r0;
    r0 = 0x1422F680u;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    goto L08232910;
L08232934:
    r0 = r5;
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0xE678u;
    r2 = r0 - 0x000003E8u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if ((fC && !fZ)) goto L08232964;
L08232948:
    r7 = 0x1422F680u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r3 = r6;
    r2 = r6;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_08309850(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = r6;
    r2 = r5;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08232910;
L08232964:
    r1 = 0x0831461Au;
    r2 = 0x00000400u;
    goto L082328bc;
L0823296c:
    r1 = 0x0831464Au;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L082329ac;
L08232976:
    r6 = 0x0425B5A4u;
    r8 = 0x0831465Eu;
    r7 = 0x00000021u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
L08232980:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    if (fZ) goto L08232802;
L08232986:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r3 == 0) goto L082329a8;
L0823298a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    if (r3 == 0) goto L082329a8;
L0823298e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    if (r3 == 0) goto L082329a8;
L08232992:
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x00000400u - r5;
    { uint64_t _s = (uint64_t)(r4) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000020u - r7;
    r2 = r8;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r5 = r5 + r0;
L082329a8:
    { uint64_t _s = (uint64_t)(r6) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08232980;
L082329ac:
    r1 = 0x0831466Du;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232a3c;
L082329b8:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232a34;
L082329c6:
    r1 = r0;
    r0 = 0x0830FD27u;
    r6 = 0x0425B380u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L082329da;
L082329d2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 532)) = (uint32_t)r3;
    goto L082329e8;
L082329da:
    r0 = 0x08314DD9u;
    r1 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232a1c;
L082329e4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 532)) = (uint32_t)r0;
L082329e8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x170Cu;
    { int64_t _d = (int64_t)(r3) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000064u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082329fc;
L082329f4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 544));
    { int64_t _d = (int64_t)(r3) - (0x000000A0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000A0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232a2c;
L082329fc:
    r0 = 0x0425B380u;
    r0 = ext_081df5cc(r0, r1, r2, r3);
    r1 = 0x0425B7CCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r0 = 0x01020005u;
    r0 = ext_08309870(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232914;
L08232a10:
    r1 = 0x06093A4Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08232a14:
    r0 = 0x08339174u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08232914;
L08232a1c:
    r0 = r5;
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0x000000A0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 544)) = (uint32_t)r3;
    goto L082329d2;
L08232a2c:
    r1 = 0x08314678u;
    r2 = 0x00000400u;
    goto L082328bc;
L08232a34:
    r1 = 0x083146B1u;
    r2 = 0x00000400u;
    goto L082328bc;
L08232a3c:
    r1 = 0x083146E7u;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232baa;
L08232a4a:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823284e;
L08232a5a:
    r1 = 0x083146F3u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232b68;
L08232a66:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08232a96;
L08232a72:
    r1 = r0;
    r0 = 0x0830C99Fu;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232b3c;
L08232a7e:
    r3 = 0x0425B380u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r1 = r0;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08232a88:
    { uint64_t _s = (uint64_t)(r0) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000210u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000210u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232ab2;
L08232a90:
    if (r1 == 0) goto L08232a96;
L08232a92:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
L08232a96:
    r0 = 0x0425B380u;
    r0 = ext_081df5cc(r0, r1, r2, r3);
    r1 = 0x0425B7CCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r0 = 0x01020005u;
    r0 = ext_08309870(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232914;
L08232aac:
    r1 = 0x06093A8Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08232a14;
L08232ab2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r0)) = (uint32_t)r5;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0xA5A5A5A5u;
    goto L08232a88;
L08232b3c:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232a96;
L08232b40:
    r0 = 0x0833870Au;
    r1 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232a96;
L08232b4c:
    r3 = 0x0425B380u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r1 = r0;
    r5 = r0;
L08232b56:
    { uint64_t _s = (uint64_t)(r0) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000210u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000210u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232a90;
L08232b5e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r0)) = (uint32_t)r5;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x5A5A5A5Au;
    goto L08232b56;
L08232b68:
    r0 = r5;
    r0 = ext_08305484(r0, r1, r2, r3);
    r5 = 0x0425B380u;
    { int64_t _d = (int64_t)(r0) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 516)) = (uint32_t)r0;
    if ((!fC || fZ)) goto L08232b80;
L08232b78:
    r1 = 0x083146F7u;
    r2 = 0x00000400u;
    goto L082328bc;
L08232b80:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08306578(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0830C99Fu;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232ba6;
L08232b94:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08232b96:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 516));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 520)) = (uint32_t)r3;
    r5 = r5 + sh_lsl(r2, 4u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    goto L08232a96;
L08232ba6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08232b96;
L08232baa:
    r1 = 0x08314737u;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232c50;
L08232bb6:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823284e;
L08232bc6:
    r1 = r0;
    r0 = 0x0830FD27u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232bf4;
L08232bd0:
    r3 = 0x0425B380u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 528)) = (uint32_t)r2;
L08232bd8:
    r0 = 0x0425B380u;
    r0 = ext_081df5cc(r0, r1, r2, r3);
    r1 = 0x0425B7CCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r0 = 0x01020005u;
    r0 = ext_08309870(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232914;
L08232bee:
    r1 = 0x06093ACBu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08232a14;
L08232bf4:
    r0 = 0x08314DD9u;
    r1 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232c06;
L08232bfe:
    r3 = 0x0425B380u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 528)) = (uint32_t)r0;
    goto L08232bd8;
L08232c06:
    r0 = r5;
    r0 = ext_08305484(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if ((!fC || fZ)) goto L08232c2c;
L08232c12:
    r1 = 0x08314746u;
    r2 = 0x00000400u;
L08232c18:
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08232814;
L08232c2c:
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r1 = 0x083153CDu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08306578(r0, r1, r2, r3);
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0x0425B380u;
    r2 = 0x000000A1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 + sh_lsl(r5, 4u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 544)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 528)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 528)) + 4) = r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r0;
    goto L08232bd8;
L08232c50:
    r1 = 0x0831476Cu;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232d00;
L08232c5c:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232cf8;
L08232c6a:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = 0x0830FD27u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    if (r0 != 0) goto L08232c9e;
L08232c76:
    r3 = 0x0425B380u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 540)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 532)) = (uint32_t)r2;
L08232c82:
    r0 = 0x0425B380u;
    r0 = ext_081df5cc(r0, r1, r2, r3);
    r1 = 0x0425B7CCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r0 = 0x01020005u;
    r0 = ext_08309870(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232914;
L08232c98:
    r1 = 0x06093B0Au;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08232a14;
L08232c9e:
    r0 = 0x08314DD9u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    if (r0 != 0) goto L08232cb2;
L08232caa:
    r3 = 0x0425B380u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 540)) = (uint32_t)r0;
    goto L08232c82;
L08232cb2:
    r0 = 0x08314779u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232cd4;
L08232cba:
    r3 = 0x0425B380u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 540));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232ccc;
L08232cc4:
    r1 = 0x0831477Fu;
    r2 = 0x00000400u;
    goto L08232c18;
L08232ccc:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 540)) = (uint32_t)r2;
    goto L08232c82;
L08232cd4:
    r1 = 0x083147B1u;
    r2 = 0x00000400u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    goto L08232c82;
L08232cf8:
    r1 = 0x083147B1u;
    r2 = 0x00000400u;
    goto L08232c18;
L08232d00:
    r1 = 0x083147D0u;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232d68;
L08232d0a:
    r5 = 0x0425B380u;
    r2 = 0x083147E4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 540));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 528));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 532));
    r8 = 0x08314853u;
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r7 = 0x00000021u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
L08232d34:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    if (fZ) goto L08232802;
L08232d3a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r3 == 0) goto L08232d64;
L08232d3e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    if (r3 == 0) goto L08232d64;
L08232d42:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L08232d64;
L08232d46:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x00000400u - r6;
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000020u - r7;
    r2 = r8;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r6 = r6 + r0;
L08232d64:
    { uint64_t _s = (uint64_t)(r5) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08232d34;
L08232d68:
    r1 = 0x0831487Du;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232e44;
L08232d74:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823284e;
L08232d84:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = 0x0830FD27u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    if (r0 != 0) goto L08232db6;
L08232d90:
    r2 = 0x1420B4ECu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x0425B7C8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L08232d9a:
    r0 = 0x0425B7C8u;
    r0 = ext_081df5cc(r0, r1, r2, r3);
    r1 = 0x0425B7CCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r0 = 0x01020005u;
    r0 = ext_08309870(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232914;
L08232db0:
    r1 = 0x06093B49u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08232a14;
L08232db6:
    r0 = 0x08314DD9u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    if (r0 != 0) goto L08232dc8;
L08232dbe:
    r3 = 0x1420B4ECu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = 0x0425B7C8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L08232d9a;
L08232dc8:
    r1 = 0x0831488Du;
    r2 = 0x00000400u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
L08232dd4:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08232818;
L08232e44:
    r1 = 0x083148B4u;
    r0 = r5;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232f0a;
L08232e52:
    r1 = 0x083153CDu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08232e92;
L08232e5e:
    r0 = ext_08305484(r0, r1, r2, r3);
    r1 = 0x083153CDu;
    r7 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = r6;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08232e78;
L08232e72:
    r0 = ext_08305484(r0, r1, r2, r3);
    r5 = r0;
L08232e78:
    r8 = 0x14235518u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    if (r6 == 0) goto L08232e96;
L08232e82:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0823284e;
L08232e8a:
    r1 = 0x083149ACu;
    r2 = 0x00000400u;
    goto L08232c18;
L08232e92:
    r7 = r0;
    goto L08232e78;
L08232e96:
    if (r7 == 0) goto L08232e9a;
L08232e98:
    if (r5 != 0) goto L08232ea2;
L08232e9a:
    r1 = 0x083148BDu;
    r2 = 0x00000400u;
    goto L08232c18;
L08232ea2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r3 = 0x1423551Cu;
    r1 = 0x083144FEu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r7;
    r3 = 0x14235514u;
    r0 = 0x08232601u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    r3 = 0x14235520u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000200u;
    r3 = r6;
    r0 = ext_0830a160(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08232edc;
L08232eca:
    r2 = 0x08314933u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    r3 = r7;
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L08232802;
L08232edc:
    r1 = 0x08314565u;
    r2 = 0x00000400u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r3 = (r3 | 0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r6;
    goto L0823284e;
L08232f0a:
    r0 = r5;
    r1 = 0x08313C12u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08232f5c;
L08232f16:
    r6 = 0x14235518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232f30;
L08232f1e:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08232f4c;
L08232f22:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823284e;
L08232f28:
    r1 = 0x08314A35u;
    r2 = 0x00000400u;
    goto L082328bc;
L08232f30:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r3 = 0x14235520u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08308e20(r0, r1, r2, r3);
L08232f48:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r5;
    goto L0823284e;
L08232f4c:
    r3 = 0x14235514u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    goto L082328ae;
L08232f5c:
    r1 = 0x0831488Du;
    r2 = 0x00000400u;
    goto L08232c18;
L08232f64:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    goto L08232dd4;
L08232f6c:
    r0 = 0xFFFFFFFFu;
    goto L08232856;
    return r0;
}
