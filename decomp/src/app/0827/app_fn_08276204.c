/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96
 * compared zero failures, bespoke 142 compared (68 HAND cases in
 * verify_ej.py _cases_08276204 plus the merged CQ/synth corpus)
 * zero failures; block coverage 175/175.
 * The function is a message-id dispatcher (entry r1 = id, r2 = a
 * second record pointer, r3 = payload, entry r0 == 0).
 * 0x08281a7a(payload) is modelled per case; its result gates most
 * arms. The id compare tree plus a TBH on ids 0x0c000405..413
 * select: the 0x0c000427..429 / 43d / 43e context-cell arm, the
 * 0x0c000803 / 80d / 811 record arms, the 0x0c00080f send arm, the
 * big 0x0c010003 record build, the 0x0c010014 / 0x0c0100f8 /
 * 0x0c01002e / 0x0c0100d0 / 0x0c0105ff record arms, the
 * 0x0c00fd80 lookup arm, the 0x0c010004 arm (two 0x08296644
 * probes, an 0x08281ef2 record whose signed +0x14 halfword gates
 * the 0x08276a24 fill, and the 0x082757dc pair), and the
 * 0x0c01002c descriptor arm. Lookup helpers (0x08275274,
 * 0x08274ef8, 0x08281ef2, 0x082752bc) are modelled to formed
 * scratch records and the 0x14241518 context cells are poked
 * per case.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fea6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081feb4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bcb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bd08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274ef8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274f34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082751e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827522c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082755bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082756cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827570c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277acc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08278198(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827b114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297520(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08276204(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08276204;
L08276204:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    r8 = r2;
    r5 = r3;
    if (r0 == 0) goto L0827624c;
L08276212:
    r3 = r1;
    r0 = 0x0830F803u;
    r1 = 0x0604B848u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D7992u;
    r3 = 0x057Eu;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
L08276244:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827624c:
    if (r3 != 0) goto L0827625c;
L0827624e:
    r2 = 0x060D7A02u;
    r3 = 0x0584u;
    r1 = r2 + 0x00000051u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827625c:
    r0 = r5;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r1 = 0x0604B7EBu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    r3 = r0;
    r6 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0C000811u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082766fa;
L0827627a:
    if ((fC && !fZ)) goto L08276320;
L0827627c:
    r3 = r3 - 0x000003FEu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082762b8;
L08276284:
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082762da;
L0827628a:
    r7 = r7 + 0xF4000000u;
    r7 = r7 - 0x00000405u;
    { int64_t _d = (int64_t)(r7) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Eu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082762da;
L08276296:
    switch (r7) {
    case 0: goto L08276656;
    case 1: goto L08276774;
    case 2: goto L082762da;
    case 3: goto L08276668;
    case 4: goto L082762da;
    case 5: goto L082762da;
    case 6: goto L082762da;
    case 7: goto L082762da;
    case 8: goto L082762da;
    case 9: goto L082762da;
    case 10: goto L082762da;
    case 11: goto L082762da;
    case 12: goto L08276642;
    case 13: goto L082762da;
    case 14: goto L08276674;
    default: return r0; }
L082762b8:
    r3 = 0x0C00080Du;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827670e;
L082762c0:
    if ((fC && !fZ)) goto L08276312;
L082762c2:
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082766b2;
L082762ca:
    if ((fC && !fZ)) goto L082762da;
L082762cc:
    r3 = r3 - 0x000003DAu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082762de;
L082762d4:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082762ea;
L082762da:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08276244;
L082762de:
    r7 = r7 + 0xF4000000u;
    r7 = r7 - 0x0000043Du;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082762da;
L082762ea:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L082762ee:
    r0 = 0x14241518u;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 376));
    r3 = r0;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08276698;
L082762fc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 372));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276698;
L08276306:
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000174u;
L0827630c:
    r0 = ext_082755bc(r0, r1, r2, r3);
    goto L08276244;
L08276312:
    r3 = 0x0C00080Fu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L08276318:
    r0 = 0x1000012Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    goto L0827666e;
L08276320:
    r3 = 0x0C01002Cu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082769e4;
L08276328:
    if ((fC && !fZ)) goto L082765d8;
L0827632c:
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827689e;
L08276334:
    if ((fC && !fZ)) goto L08276548;
L08276338:
    r3 = r3 - 0x00000284u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276750;
L08276342:
    r3 = r3 + 0x00000283u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L0827634a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = r7;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08276360;
L08276356:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08274f34(r0, r1, r2, r3);
    r4 = r0;
L08276360:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827681a;
L08276366:
    r0 = ext_081feb4c(r0, r1, r2, r3);
    if (r0 == 0) goto L08276386;
L0827636c:
    r0 = ext_08297520(r0, r1, r2, r3);
    if (r0 != 0) goto L08276386;
L08276372:
    r0 = ext_082953f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082767ee;
L0827637c:
    r0 = ext_082953f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082767fa;
L08276386:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276808;
L0827638c:
    r0 = r4;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L082763a8;
L08276394:
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L082763a8;
L0827639e:
    r3 = 0x14241518u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 449)) = (uint8_t)r0;
    r0 = ext_0827117c(r0, r1, r2, r3);
L082763a8:
    r3 = 0x00008000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082763e0;
L082763b4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276802;
L082763be:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00002000u;
    }
    if (fZ) {
        r3 = 0x00004000u;
    }
L082763ca:
    r3 = r3 - 0x00008000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 396));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082763e0;
L082763da:
    r0 = r4;
    r0 = ext_08278198(r0, r1, r2, r3);
L082763e0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    r0 = r4;
    r0 = ext_0826bcb0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x0604B658u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x1000FFFFu;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r2 = 0x142086B0u;
    r3 = 0x08274F8Du;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x1000FFFFu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282cb4(r0, r1, r2, r3);
    if (r0 == 0) goto L0827641c;
L0827640c:
    r2 = 0x060D7B6Au;
    r3 = 0x066Au;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827641c:
    r0 = r4;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 == 0) goto L08276430;
L08276424:
    r3 = 0x14241518u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 450));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
L08276430:
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    if (r0 == 0) goto L0827643e;
L08276438:
    r0 = r4;
    r0 = ext_0827b114(r0, r1, r2, r3);
L0827643e:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827a8a0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r3;
    r3 = 0x00000140u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r3;
    r3 = 0x0C28u;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r1 = r2;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r5 = 0x00000004u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 983)) = (uint32_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & 0x000000BEu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082764a2;
L0827647a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r3 = 0xCC18u;
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r3;
    r3 = 0x040Fu;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r1 = r2;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 991)) = (uint32_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
L082764a2:
    r1 = 0x1424152Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000023u;
    r0 = ext_08283808(r0, r1, r2, r3);
    if (r0 == 0) goto L082764c8;
L082764b0:
    r3 = 0x14241518u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 352));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082764c8;
L082764ba:
    r0 = ext_082972cc(r0, r1, r2, r3);
    if (r0 == 0) goto L082764c8;
L082764c0:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08277acc(r0, r1, r2, r3);
L082764c8:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082756cc(r0, r1, r2, r3);
    r0 = r4;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827a830(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L082764e4:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = 0x08276AA5u;
    r0 = (r0 | 0x10000000u);
    r2 = 0x2710u;
    r1 = r4;
    r0 = (r0 | 0x000F0000u);
    goto L082766f4;
L08276548:
    r3 = 0x0C010014u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L08276550:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L0827655e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276576;
L08276566:
    r2 = 0x060D7A5Au;
    r3 = 0x0604u;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08276576:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08276596;
L08276584:
    r0 = r4;
    r0 = ext_0827522c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109)) = (uint8_t)r3;
L08276596:
    r2 = 0x142086B0u;
    r3 = 0x08274F8Du;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x1000FFFFu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282cb4(r0, r1, r2, r3);
L082765a4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x0604B69Cu;
    r0 = 0x0830F803u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r3;
L082765d0:
    r0 = 0x1000011Fu;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r1 = r6;
    goto L0827666e;
L082765d8:
    r3 = 0x0C0100F8u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276790;
L082765e0:
    r4 = 0x00000000u;
    if ((fC && !fZ)) goto L08276612;
L082765e6:
    { int64_t _d = (int64_t)(r3) - (0x000000CAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000CAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082767ba;
L082765ee:
    { uint64_t _s = (uint64_t)(r3) + (0x000000A2u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x000000A2u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08276244;
L082765f6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = r3;
    r0 = ext_08275274(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276a64;
L0827660a:
    r2 = r0;
    r1 = r4;
    r0 = 0x10000127u;
    goto L08276898;
L08276612:
    r3 = 0x0C0105FFu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08276244;
L0827661a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = (r3 | sh_lsl(r0, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L0827662e:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L08276634:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 109));
    r3 = (r3 | 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 109)) = (uint8_t)r3;
    goto L08276244;
L08276642:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L08276648:
    r1 = 0x0604B7ADu;
    r0 = 0x0830F803u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L082762da;
L08276656:
    r1 = r6;
    r0 = r8;
    if (r6 == 0) goto L08276662;
L0827665c:
    r0 = ext_0827570c(r0, r1, r2, r3);
    goto L082762da;
L08276662:
    r0 = ext_082756cc(r0, r1, r2, r3);
    goto L082762da;
L08276668:
    r0 = 0x10000122u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r6;
L0827666e:
    r0 = ext_08272104(r0, r1, r2, r3);
    goto L082762da;
L08276674:
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r3 = 0x14241518u;
    r1 = 0x08274EDDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L0827668e:
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25)) = (uint8_t)r3;
L08276692:
    r0 = ext_08275c34(r0, r1, r2, r3);
    goto L082762da;
L08276698:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 388));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L082766a2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 384));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L082766ac:
    r0 = 0x14241698u;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827630c;
L082766b2:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L082766b8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L082766c2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082766c4:
    { int64_t _d = (int64_t)(r6) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000001Au)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 32)) = (uint16_t)r3;
    if (fZ) goto L082766d0;
L082766cc:
    { int64_t _d = (int64_t)(r6) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Cu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082766ea;
L082766d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 109));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082766ea;
L082766d8:
    r0 = r8;
    r0 = ext_082751e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 109));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 109)) = (uint8_t)r3;
L082766ea:
    r2 = 0x142086B0u;
    r3 = 0x08274F8Du;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x1000FFFFu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082766f4:
    r0 = ext_08282cb4(r0, r1, r2, r3);
    goto L082762da;
L082766fa:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L08276700:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L0827670a:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082766c4;
L0827670e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L0827671e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 66));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    r1 = 0x0604B741u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 952)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    if (r6 == 0) goto L0827673a;
L08276736:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r8;
L0827673a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r0 = 0x10000129u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r1 = r6;
    goto L0827666e;
L08276750:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r0 = ext_08274ef8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L0827675e:
    if (r6 != 0) goto L08276764;
L08276760:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r3;
L08276764:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000005u;
    }
    if (fZ) {
        r1 = 0x00000004u;
    }
L0827676e:
    r0 = ext_082755bc(r0, r1, r2, r3);
    goto L082762da;
L08276774:
    { int64_t _d = (int64_t)(r6) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Cu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082762da;
L0827677a:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 22));
    r1 = 0x0604B6EDu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r0 = 0x0830F803u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L082762da;
L08276790:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L0827679e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082765a4;
L082767a8:
    r2 = 0x060D7AE2u;
    r3 = 0x061Bu;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L082765a4;
L082767ba:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r4;
    r0 = ext_08275274(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L082767ca:
    r3 = 0x14241518u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 33)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 448));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082762da;
L082767da:
    if (r6 != 0) goto L082767ea;
L082767dc:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint8_t)r3;
L082767e2:
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    goto L082765d0;
L082767ea:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082767e2;
L082767ee:
    r0 = r4;
    r0 = ext_082953fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827637c;
L082767fa:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08277cc4(r0, r1, r2, r3);
    goto L08276386;
L08276802:
    r3 = 0x00003000u;
    goto L082763ca;
L08276808:
    r2 = 0x060D7BDCu;
    r3 = 0x000006A0u;
    r1 = r2 + 0x00000051u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L08276244;
L0827681a:
    if (r4 == 0) goto L08276888;
L0827681c:
    { int64_t _d = (int64_t)(r6) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Bu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x000000B0u;
    }
    { uint64_t _s = (uint64_t)(r4) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0827682e;
L08276828:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826bd08(r0, r1, r2, r3);
L0827682e:
    r1 = r6;
    r0 = r4;
    goto L0827665c;
L08276888:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x10000101u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r1 = r6;
L08276898:
    r0 = ext_08272104(r0, r1, r2, r3);
    goto L08276244;
L0827689e:
    r0 = ext_08296644(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (r0 == 0) goto L082768d4;
L082768a6:
    r3 = 0x040Au;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 991)) = (uint32_t)r0;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r3;
L082768c8:
    r2 = 0x08276C1Du;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    goto L082762da;
L082768d4:
    r0 = ext_08296644(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082768a6;
L082768dc:
    r3 = 0x14241518u;
    r1 = 0x08274F21u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    r2 = r6;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082768f4;
L082768ee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827697c;
L082768f4:
    r1 = 0x1424152Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08283808(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827697c;
L08276902:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276918;
L08276908:
    r2 = 0x060D7C2Fu;
    r3 = 0x06CEu;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08276918:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r3 = (r3 | sh_lsl(r1, 8u));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r0 = r6;
    r1 = (r3 | sh_lsl(r1, 16u));
    r0 = ext_081fea6c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r0;
    if ((fC && !fZ)) goto L08276940;
L08276934:
    r0 = 0x0C000409u;
    r0 = ext_08282c98(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08276962;
L0827693e:
    r4 = 0x0000000Du;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08276940:
    r3 = 0x040Au;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 991)) = (uint32_t)r0;
    r0 = ext_08283798(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r4;
    goto L082768c8;
L08276962:
    r1 = r5;
    r0 = r6;
    r0 = ext_08274f34(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827693e;
L0827696e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25)) = (uint8_t)r3;
    r0 = ext_08275c34(r0, r1, r2, r3);
    goto L08276244;
L0827697c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = (r3 & 0x000000FDu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827693e;
L08276984:
    r0 = ext_082757dc(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L082769b6;
L0827698c:
    r0 = r4;
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 != 0) goto L082769b6;
L08276994:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    if (r3 == 0) goto L082769b0;
L0827699e:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r1 = 0x0604B602u;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L082769b0:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082769b2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    goto L08276692;
L082769b6:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08276692;
L082769bc:
    r3 = r1;
    r0 = 0x0830F803u;
    r1 = 0x0604B5C0u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    if (r3 == 0) goto L082769e0;
L082769ce:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r1 = 0x0604B56Au;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L082769e0:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082769b2;
L082769e4:
    r3 = 0x14241518u;
    r1 = 0x08274F21u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L08276a06;
L082769f6:
    r0 = ext_082757dc(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L08276a1c;
L082769fe:
    r0 = ext_082757dc(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L08276a1c;
L08276a06:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D7C99u;
    r3 = 0x0716u;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L082762da;
L08276a1c:
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + 20)));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08276a52;
L08276a24:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L08276a2c;
L08276a28:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
L08276a2c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    if (r6 != 0) goto L08276a4a;
L08276a44:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    goto L0827676e;
L08276a4a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r4;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    goto L0827630c;
L08276a52:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082762da;
L08276a58:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    r0 = ext_0828380c(r0, r1, r2, r3);
    goto L082762da;
L08276a64:
    r1 = 0x0604B506u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L082762da;
    return r0;
}
