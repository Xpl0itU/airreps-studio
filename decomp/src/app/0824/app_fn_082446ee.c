/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion
 * under the maintainer's dead-arm gate (2026-12-18): all reachable
 * blocks covered + zero failures + dead blocks proven unreachable by
 * recorded invariants + arms reproduced as unreachable C.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96 compared
 * zero failures, bespoke 32 compared (14 HAND cases in verify_ej.py
 * _cases_082446ee) zero failures; block coverage 105/107 reachable +
 * 2 proven dead.
 * Descriptor-driven table builder: entry r0 = descriptor, r1 = output
 * byte cell, r2 = limit byte. The head derives a scale from the
 * descriptor type bytes; 0x0824443c fills two frame count bytes
 * (modelled with register-relative writes; their doubled uxtb values
 * r8 and sb drive every sum check); a per-8 batch loop calls
 * 0x08247060 / 0x0824701c; two record sweeps (stride 0x18c, helper
 * 0x08244428 modelled to a fixed halfword) and a final 0x63-stride
 * copy loop complete the table.
 * DEAD BLOCKS 0x082447d0, 0x082449ea -- invariant: r8 and sb are the
 * uxtb-doubled count bytes (r8 = uxtb(2*A), sb = uxtb(2*B)), so the
 * sum r8 + sb is zero only when (r8 | sb) == 0; the head check at
 * 0x0824476c returns -1 exactly when (r8 | sb) == 0, before either
 * block can be reached. 0x082447d0 is the cbz arm at 0x082447c0 on
 * that sum (set at 0x082447ac); 0x082449ea is the beq arm at
 * 0x08244856 on the same sum recomputed at 0x0824484c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08244428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824443c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824701c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08247060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_082446ee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082446ee;
L082446ee:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint8_t *)((_frame + 852)) = (uint8_t)r3;
    r4 = r0;
    r10 = r1;
    r5 = r2;
    r1 = r7;
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 853)) = (uint8_t)r7;
    *(volatile uint8_t *)((_frame + 854)) = (uint8_t)r7;
    *(volatile uint8_t *)((_frame + 855)) = (uint8_t)r7;
    if (r4 != 0) goto L08244728;
L0824471c:
    r2 = 0xFFFFFFFFu;
L08244720:
    r0 = r2;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08244728:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082447a0;
L0824472e:
    if (r3 != 0) goto L0824473e;
L08244730:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082447a4;
L08244736:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    if (r7 == 0) goto L082447a4;
L0824473a:
    r7 = sh_lsl(r7, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r7 & 0xFFu;
L0824473e:
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0824471c;
L08244742:
    r2 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Eu;
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Du;
    r0 = r4;
    r0 = ext_0824443c(r0, r1, r2, r3);
    r8 = *(volatile uint8_t *)((_frame + 853));
    r9 = *(volatile uint8_t *)((_frame + 854));
    r8 = r8 << (0x00000001u & 0xFFu);
    r9 = r9 << (0x00000001u & 0xFFu);
    r8 = r8 & 0xFFu;
    r9 = r9 & 0xFFu;
    r3 = (r8 | r9);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824471c;
L0824476e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    if (r3 != 0) goto L08244776;
L08244772:
    *(volatile uint8_t *)((_frame + 852)) = (uint8_t)r3;
L08244776:
    r1 = *(volatile uint8_t *)((_frame + 852));
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244ad6;
L08244780:
    r5 = r5 - r1;
    r5 = r5 & 0xFFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r5 = r5 + r7;
    }
    if (fC) {
        r5 = r5 & 0xFFu;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082447a8;
L08244792:
    r2 = r9 + r8;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082447ac;
L0824479a:
    r2 = ~0x00000002u;
    goto L08244720;
L082447a0:
    r7 = 0x00000080u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824473e;
L082447a4:
    r7 = 0x00000060u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824473e;
L082447a8:
    { int64_t _d = (int64_t)(r8) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r5)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824479a;
L082447ac:
    r0 = r9 + r8;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r0 & 0xFFu;
L082447b6:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824491a;
L082447bc:
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082447d4;
L082447c0:
    if (r0 == 0) goto L082447d0;
L082447c2:
    r5 = r5 - r12;
    r6 = r6 + r12;
    r5 = r5 & 0xFFu;
    r6 = r6 & 0xFFu;
L082447cc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    goto L082447b6;
/* UNREACHABLE ARM -- block 0x082447d0 */
L082447d0:
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082447cc;
L082447d4:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824494c;
L082447da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    if (fZ) goto L08244720;
L082447e4:
    { int64_t _d = (int64_t)(r6) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000080u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08244adc;
L082447ea:
    { uint64_t _s = (uint64_t)(r1) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 - r7;
    }
    if ((fN == fV)) {
        r1 = r1 + r6;
    }
    if ((fN == fV)) {
        r1 = r1 & 0xFFu;
    }
    if ((fN != fV)) {
        r1 = r3 & 0xFFu;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10)) = (uint8_t)r1;
    r11 = 0x00000000u;
    r10 = r6;
L08244802:
    r3 = r11 << (0x00000003u & 0xFFu);
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r10) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000008u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 844));
    if ((fC && !fZ)) goto L08244950;
L08244814:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244844;
L0824481a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Cu;
    r0 = 0x000000FEu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r3;
    r0 = ext_08247060(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0824495e;
L0824482c:
    r3 = *(volatile uint32_t *)((_frame + 844));
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r2 = r10 & 0xFFFFu;
    r1 = r1 + r3;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824701c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r0;
    if (fZ) goto L0824495e;
L08244844:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
L08244846:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08244a0e;
L0824484c:
    r3 = r9 + r8;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082449ee;
L08244856:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082449ea;
L0824485c:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFu;
    r7 = r4;
    r10 = 0x00000000u;
    r11 = 0x000000C6u;
L0824486a:
    { int64_t _d = (int64_t)(r10) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000003u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824499a;
L08244872:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824487e;
L08244878:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082448da;
L0824487e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082448da;
L08244884:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    { int64_t _d = (int64_t)(r1) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L0824488c:
    r1 = *(volatile uint8_t *)((_frame + 855));
    { int64_t _d = (int64_t)(r1) - (0x0000007Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000007Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L08244896:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082448ac;
L0824489a:
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r0 = ext_08244428(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r3 = r4 + sh_lsl(r3, 1u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 30)) = (uint16_t)r0;
L082448ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    { int64_t _d = (int64_t)(r3) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L082448b2:
    r3 = *(volatile uint8_t *)((_frame + 855));
    { int64_t _d = (int64_t)(r3) - (0x0000007Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L082448ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082448d4;
L082448c0:
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r0 = ext_08244428(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r3 = r4 + sh_lsl(r3, 1u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 94)) = (uint16_t)r0;
L082448d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r3;
L082448da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 950));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08244916;
L082448e2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 952));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08244916;
L082448ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 960));
    { int64_t _d = (int64_t)(r3) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L082448f2:
    r3 = *(volatile uint8_t *)((_frame + 855));
    { int64_t _d = (int64_t)(r3) - (0x0000007Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L082448fa:
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r0 = ext_08244428(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 960));
    r1 = r4 + sh_lsl(r3, 1u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 962)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 960)) = (uint8_t)r3;
L08244916:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    goto L08244846;
L0824491a:
    { int64_t _d = (int64_t)(r8) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r5)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824493a;
L0824491e:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824493a;
L08244924:
    r5 = r5 - r8;
    r6 = r6 + r8;
    r5 = r5 & 0xFFu;
    r6 = r6 & 0xFFu;
L0824492e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082447cc;
L08244934:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    goto L082447b6;
L0824493a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082447cc;
L08244940:
    { int64_t _d = (int64_t)(r8) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r5)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824492e;
L08244944:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824492e;
L0824494a:
    goto L082447d4;
L0824494c:
    r2 = r5;
    goto L082447e4;
L08244950:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Cu;
    r0 = 0x000000FEu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08247060(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L08244964;
L0824495e:
    r2 = ~0x00000005u;
    goto L08244720;
L08244964:
    r3 = *(volatile uint32_t *)((_frame + 844));
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r3 = r3 + r1;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824701c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r0;
    if (fZ) goto L0824495e;
L0824497a:
    r3 = *(volatile uint8_t *)((_frame + 852));
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r10 - 0x00000008u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r3 - r7;
    }
    r10 = r10 & 0xFFu;
    *(volatile uint8_t *)((_frame + 852)) = (uint8_t)r3;
    r11 = r11 + 0x00000001u;
    goto L08244802;
L0824499a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 158));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082449e0;
L082449a2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 159));
    if (r3 != 0) goto L082449e0;
L082449a8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 168));
    { int64_t _d = (int64_t)(r3) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082449b4;
L082449b0:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08244720;
L082449b4:
    r3 = *(volatile uint8_t *)((_frame + 855));
    { int64_t _d = (int64_t)(r3) - (0x0000007Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L082449bc:
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r0 = ext_08244428(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 168));
    r3 = r11 * r10 + r3;
    r3 = r4 + sh_lsl(r3, 1u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 170)) = (uint16_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 168));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 168)) = (uint8_t)r3;
L082449e0:
    r10 = r10 + 0x00000001u;
    r7 = r7 + 0x0000018Cu;
    goto L0824486a;
/* UNREACHABLE ARM -- block 0x082449ea */
L082449ea:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08244916;
L082449ee:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244916;
L082449f2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r7;
    r6 = r4;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = 0x00000001u;
    lr_ = 0x00000063u;
L08244a00:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244720;
L08244a06:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = lr_ * r5;
    goto L08244ac6;
L08244a0e:
    { int64_t _d = (int64_t)(r8) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r6)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08244a84;
L08244a12:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244a84;
L08244a18:
    r6 = r6 - r8;
    r6 = r6 & 0xFFu;
    r10 = r4;
    r11 = 0x00000000u;
L08244a24:
    { int64_t _d = (int64_t)(r11) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000003u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08244a36;
L08244a2a:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244916;
L08244a30:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = r7 & 0xFFu;
    goto L08244846;
L08244a36:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 158));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08244a7a;
L08244a3e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 159));
    if (r1 != 0) goto L08244a7a;
L08244a44:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 168));
    { int64_t _d = (int64_t)(r1) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000003Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L08244a4c:
    r1 = *(volatile uint8_t *)((_frame + 855));
    { int64_t _d = (int64_t)(r1) - (0x0000007Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000007Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082449b0;
L08244a54:
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000000Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000010u;
    r0 = ext_08244428(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 168));
    r3 = 0x000000C6u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3 * r11 + r1;
    r1 = r4 + sh_lsl(r1, 1u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 170)) = (uint16_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 168));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 168)) = (uint8_t)r1;
L08244a7a:
    r11 = r11 + 0x00000001u;
    r10 = r10 + 0x0000018Cu;
    goto L08244a24;
L08244a84:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244916;
L08244a8a:
    { int64_t _d = (int64_t)(r8) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r5)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08244a2a;
L08244a8e:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08244a2a;
L08244a94:
    goto L082449f2;
L08244a96:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r4 + sh_lsl(r1, 2u);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 298));
    if (r0 != 0) goto L08244ac2;
L08244aa2:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r7;
    r0 = r4 + sh_lsl(r0, 2u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 298)) = (uint8_t)r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 299)) = (uint8_t)r3;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 300));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 300)) = (uint8_t)r8;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 301));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 301)) = (uint8_t)r0;
L08244ac2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
L08244ac6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 168));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08244a96;
L08244ace:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r6 = r6 + 0x0000018Cu;
    goto L08244a00;
L08244ad6:
    r2 = ~0x00000001u;
    goto L08244720;
L08244adc:
    r2 = ~0x00000003u;
    goto L08244720;
    return r0;
}
