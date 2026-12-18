/*
 * lc_fn_08348098 -- S865 CM4, span 550.
 *
 * Task FA2: full-chain PASS, converted under the
 * maintainer's 2026-12-18 dead-arm gate: all reachable
 * blocks covered (48/50) + zero failures across std
 * PASS (128 seeded cases, 128 completed), gen 148,
 * gen2 96 and bespoke 17 compared (HAND 17 in
 * verify_ej.py), and the 2 uncovered blocks proven
 * unreachable by a recorded invariant:
 *   0x083482a0, 0x083482a4 -- the r0 == 3 arm of the
 *   0x0834829c dispatch in the r0 == 1 histogram loop.
 *   Invariant: at every arrival at the loop head
 *   (0x083481d4) r0 is 1 or 2. The body is entered
 *   only with entry r0 == 1 (the 0x083480b0 gate);
 *   the only r0 writes in the body are 0x083481ea
 *   (r0 = 2), 0x08348204 (r0 = 3, inside the
 *   0x08348202 arm), the sdiv at 0x0834821c, and
 *   0x0834822e (r0 = 1) -- and every path from the
 *   0x08348202/0x08348206 region to the back-edge
 *   passes 0x0834822e, so r0 == 3 never survives an
 *   iteration boundary. Hence at 0x0834829c r0 == 2
 *   whenever r0 != 1, the beq to 0x083481ec is always
 *   taken, and neither 0x083482a0 nor its target arm
 *   0x083482a4 can execute. The arms are reproduced
 *   below as unreachable C, per the gate.
 * The r0 == 2 walk's MMIO gate ([0xb0010608]h &
 * 0x40c0 == 0) is opened by choosing bespoke case
 * seeds whose harness-seeded page at 0xb0010000
 * clears the mask. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5e4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_08348098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08348098;
L08348098:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142450CCu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 442));
    if (r2 != 0) goto L083480b4;
L083480a6:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (fZ) goto L083480d0;
L083480ac:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083480b8;
L083480b0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083481ae;
L083480b4:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083482b8;
L083480b8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0834aef4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 22));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 - sh_lsl(r3, 2u);
    r0 = (r0 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92)) = (uint32_t)r0;
    goto L083480b4;
L083480d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348288;
L083480da:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = 0x40C0u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083482b8;
L083480ea:
    r0 = ext_0835e5e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 392));
    r5 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834818e;
L083480f8:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388));
L083480fc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L08348194;
L08348102:
    r3 = r6 + 0x00000140u;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint8_t)r3;
L08348118:
    r3 = (r5 & ~0x00000001u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & ~0xF0000000u);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 >> 2) & 0x000000FFu;
    r2 = (r2 >> 2) & 0x000000FFu;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000002Au;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x00000003u;
    }
    r1 = r1 + r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08348140:
    r5 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0834816c;
L08348146:
    { uint64_t _s = (uint64_t)(r2) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L083481a2;
L0834814c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r6 = r6 + 0x00000140u;
    r6 = (r6 & ~0xF0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint8_t)r3;
L0834816c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x00000001u;
    }
    if (fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    }
    if (fC) {
        r3 = 0x00000000u;
    }
    if (fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint8_t)r3;
    }
    r2 = 0xFFFFFFFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 388)) + 4) = r3;
    goto L083480b4;
L0834818e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 384));
    goto L083480fc;
L08348194:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = r5;
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348102;
L083481a0:
    goto L08348118;
L083481a2:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r5;
    r1 += 1;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L08348140;
L083481ae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083480b4;
L083481b8:
    r3 = r4 + 0x0000002Au;
    r5 = 0x000000FFu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r11 = r2;
    lr_ = r2;
    r6 = r2;
    r3 = r5;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r5;
    r1 = r2;
L083481d4:
    r7 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r7;
    if (!fZ) goto L0834829c;
L083481e0:
    { int64_t _d = (int64_t)(r8) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r12)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08348232;
L083481e4:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083481ea;
L083481e8:
    r3 = r1;
L083481ea:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083481ec:
    { int64_t _d = (int64_t)(r8) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r12)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083482a6;
L083481f0:
    r7 = *(volatile uint32_t *)((_frame + 976));
    r10 = r7;
    { int64_t _d = (int64_t)(r7) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000000FFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = r1;
    }
    { int64_t _d = (int64_t)(r9) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r12)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r10;
    if ((!fC || fZ)) goto L0834823c;
L08348202:
    r5 = r1;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08348206:
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r7 * r6 + r4;
    r5 = sh_lsl(r5, 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 126)) = (uint16_t)r5;
    r5 = *(volatile uint32_t *)((_frame + 976));
    r7 = sh_lsl(r3, 0x00000002u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = 0x000000FFu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 124)) = (uint16_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 128)) = (uint8_t)r0;
    r6 = r6 & 0xFFu;
    r3 = r5;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834823c;
L08348232:
    { int64_t _d = (int64_t)(r9) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r12)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834828c;
L08348236:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r1;
    }
L0834823c:
    { int64_t _d = (int64_t)(r8) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r12)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        lr_ = lr_ + 0x00000001u;
    }
    if ((!fC || fZ)) {
        lr_ = lr_ & 0xFFu;
    }
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r9) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r12)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r12 = r11 + 0x00000001u;
    }
    r1 = r1 & 0xFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r11 = r12 & 0xFFu;
    }
    { int64_t _d = (int64_t)(r1) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000050u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083481d4;
L0834825e:
    { int64_t _d = (int64_t)(r11) - (sh_lsl(lr_, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (sh_lsl(lr_, 1u))) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0834826e;
L08348264:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834826e;
L08348268:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083482ac;
L0834826e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39)) = (uint8_t)r3;
    r3 = 0x142450C8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L083482b4;
L08348284:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
L08348288:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083482b8;
L0834828c:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834823c;
L08348290:
    r2 = r2 + r1;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & 0x000000FFu);
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834823c;
L0834829c:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083481ec;
    /* UNREACHABLE ARM -- block 0x083482a0: the r0 == 3 dispatch can never fire; at the loop head r0 is always 1 or 2 (see header invariant). */
L083482a0:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834823c;
    /* UNREACHABLE ARM -- block 0x083482a4: the r0 == 3 target arm; unreachable by the same invariant. */
L083482a4:
    goto L08348206;
L083482a6:
    r7 = 0x000000FFu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r7;
    goto L0834823c;
L083482ac:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint8_t)r6;
L083482b4:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r0;
L083482b8:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
