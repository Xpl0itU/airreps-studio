/*
 * app_fn_08289610 -- S865 stock function at 0x08289610.
 *
 * C conversion (Task FD, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FD run,
 * 2026-12-18): standard seeded differential PASS (128 cases);
 * generic directed corpora 79+66 compared, zero failures
 * (the reduced counts are the record's long-standing
 * recorded behaviour); bespoke 25 compared, zero failures;
 * block coverage 90/90. A first FD full-chain attempt died
 * in a Unicorn segfault (the record's known intermittent
 * native crash, also on FC's books); the verdict rests on
 * the completed re-run only.
 * The function is an AT-response parser: a leading-char
 * skip loop (mask 0x400009 over char-0x0a), a 17-entry
 * flash keyword table scanned with ext_081cb184 /
 * ext_08283808 (OK / ERROR / RING / +VGS / +VGM / +CCWA /
 * +CHLD / +CIND / +CLIP / +CIEV / +BVRA / +BRSF / +BSIR /
 * +CLCC / +BCS / +BIND; index 16 is unreachable, the
 * scan stops there with the type-0x14 unknown arm), then
 * ext_08289596 parses the parameter list into frame
 * pairs at [sp+0xc] and its return value (the field
 * count) bounds the +CHLD / +CIND walks. Task FD formed
 * every keyword match and per-type arm (HAND builder
 * _cases_08289610 in verify_ej.py): the compare callee
 * is modelled per occurrence up to the matching index,
 * the parameter parser is modelled with a
 * register-relative write of the whole frame plus its
 * count return, and the string bytes the arms index
 * (parentheses, digits, the X-flag classifier fields)
 * are formed in scratch.
 * Callees are external symbols (ext_*), resolved by the
 * link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08289596(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bd74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bdd8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08289610(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08289610;
L08289610:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    r2 = 0x00400009u;
    r1 = r1 + r0;
L0828961c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    r8 = r1 - r0;
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r8 = r8 & 0xFFFFu;
    r0 = r0 + 0x00000001u;
    if ((fC && !fZ)) goto L08289a5e;
L08289636:
    r3 = r2 >> (r3 & 0xFFu);
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828961c;
L08289640:
    r9 = 0x0832D580u;
L08289644:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 & 0xFFu;
    if (!fZ) goto L08289662;
L0828964a:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289956;
L08289650:
    r1 = 0x06030B65u;
    r0 = 0x0832D44Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r5;
    goto L08289750;
L08289662:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 3)));
    r0 = r6;
    r10 = r3;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r6;
    r2 = r0;
    r0 = r5;
    r0 = ext_08283808(r0, r1, r2, r3);
    r3 = r10 + 0x00000001u;
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289644;
L08289682:
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r6 = r0 & 0xFFu;
    r0 = r7;
L0828968c:
    r2 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r8)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082896f2;
L08289692:
    r2 = 0x24000001u;
L08289694:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r6));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r5 + r6;
    if ((fC && !fZ)) goto L082896aa;
L082896a2:
    r3 = r2 >> (r3 & 0xFFu);
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08289706;
L082896aa:
    r1 = r8 - r6;
    r7 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000000Cu;
    r2 = r7;
    r1 = r1 & 0xFFFFu;
    r0 = r9;
    r0 = ext_08289596(r0, r1, r2, r3);
    r3 = 0x0832D57Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + (r10 << 3)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r8 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08289956;
L082896ca:
    switch (r3) {
    case 0: goto L08289750;
    case 1: goto L08289750;
    case 2: goto L08289750;
    case 3: goto L082899f0;
    case 4: goto L082899f0;
    case 5: goto L08289722;
    case 6: goto L0828970c;
    case 7: goto L082897e0;
    case 8: goto L08289956;
    case 9: goto L08289956;
    case 10: goto L082898c0;
    case 11: goto L082898f8;
    case 12: goto L08289932;
    case 13: goto L0828991e;
    case 14: goto L08289932;
    case 15: goto L08289950;
    case 16: goto L082899f0;
    case 17: goto L08289a04;
    default: return r0; }
L082896f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r2));
    r1 = r3 - 0x00000061u;
    { int64_t _d = (int64_t)(r1) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000019u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = r3 - 0x00000020u;
    }
    if ((!fC || fZ)) {
        r3 = r3 & 0xFFu;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r2)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0828968c;
L08289706:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r6 = r0 & 0xFFu;
    goto L08289694;
L0828970c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000000Du;
    r5 = r0;
L08289714:
    r3 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08289750;
L0828971a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r6 = r3;
    goto L08289786;
L08289722:
    r1 = *(volatile uint8_t *)((_frame + 925));
    if (r1 == 0) goto L08289736;
L08289728:
    r0 = *(volatile uint8_t *)((_frame + 924));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bd74(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
L08289736:
    r1 = *(volatile uint8_t *)((_frame + 927));
    if (r1 == 0) goto L0828974a;
L0828973c:
    r0 = *(volatile uint8_t *)((_frame + 926));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r0;
L0828974a:
    r1 = *(volatile uint8_t *)((_frame + 929));
    if (r1 != 0) goto L08289754;
L08289750:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289958;
L08289754:
    r0 = *(volatile uint8_t *)((_frame + 928));
    r0 = r0 + r6;
L0828975a:
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r0;
    goto L08289750;
L08289764:
    r12 = r9 + r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + r2));
    r12 = r2 - 0x00000030u;
    { int64_t _d = (int64_t)(r12) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000009u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0828979e;
L0828977a:
    r2 = (r2 & 0x000000DFu);
    { int64_t _d = (int64_t)(r2) - (0x00000058u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000058u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000001u;
    }
L08289784:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08289786:
    r2 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08289764;
L0828978c:
    r3 = r5 - 0x00000030u;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082897aa;
L08289794:
    switch (r3) {
    case 0: goto L082897a2;
    case 1: goto L082897b0;
    case 2: goto L082897c0;
    case 3: goto L082897d0;
    case 4: goto L082897d8;
    default: return r0; }
L0828979e:
    r5 = r2;
    goto L08289784;
L082897a2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000001u);
L082897a8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
L082897aa:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08289714;
L082897b0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r6 == 0) goto L082897ba;
L082897b4:
    r3 = (r3 | 0x00000004u);
    goto L082897a8;
L082897ba:
    r3 = (r3 | 0x00000002u);
    goto L082897a8;
L082897c0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r6 == 0) goto L082897ca;
L082897c4:
    r3 = (r3 | 0x00000010u);
    goto L082897a8;
L082897ca:
    r3 = (r3 | 0x00000008u);
    goto L082897a8;
L082897d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000020u);
    goto L082897a8;
L082897d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000040u);
    goto L082897a8;
L082897e0:
    r3 = *(volatile uint8_t *)((_frame + 924));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289882;
L082897ec:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r8 = r7 + sh_lsl(r8, 1u);
    r10 = r1;
    r11 = r1;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L08289800:
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828980a;
L08289804:
    { int64_t _d = (int64_t)(r10) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000008u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08289810;
L0828980a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r10;
    goto L08289750;
L08289810:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289842;
L08289814:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289858;
L08289818:
    if (r1 != 0) goto L0828983e;
L0828981a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = r0 + r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r0));
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828983e;
L08289824:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 & 0xFFFFu;
    r0 = r0 + r5;
    r0 = ext_0828bd74(r0, r1, r2, r3);
    r3 = r4 + sh_lsl(r10, 3u);
    r2 = *(volatile uint32_t *)((_frame + 916));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r0;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828983e:
    { uint64_t _s = (uint64_t)(r7) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08289800;
L08289842:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r0) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000028u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828983e;
L0828984c:
    r1 = r4 + sh_lsl(r10, 3u);
    r3 = r3 + r2;
    r3 = r3 + r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint32_t)r3;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08289858:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r3 = r3 + r6;
    r3 = r3 + r0;
    { uint64_t _s = (uint64_t)(r5) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1));
    { int64_t _d = (int64_t)(r0) - (0x00000029u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000029u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828983e;
L0828986a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r0) - (0x00000029u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000029u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = r10 + 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r11;
    }
    if (fZ) {
        r10 = r10 & 0xFFu;
    }
    if (fZ) {
        r1 = 0x00000000u;
    }
    goto L0828983e;
L08289882:
    r10 = r4;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10)) = (uint8_t)r3;
    r10 += 5;
    r9 = 0x00000000u;
L0828988e:
    r3 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082898a4;
L08289896:
    r9 = r9 + 0x00000001u;
    { int64_t _d = (int64_t)(r9) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x0000000Au)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + 0x00000002u;
    if (!fZ) goto L082898aa;
L082898a4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r8;
    goto L08289750;
L082898aa:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -1));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10)) = (uint8_t)r0;
    r10 += 1;
    goto L0828988e;
L082898c0:
    r0 = *(volatile uint8_t *)((_frame + 924));
    r1 = *(volatile uint8_t *)((_frame + 925));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bd74(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    r0 = *(volatile uint8_t *)((_frame + 926));
    r1 = *(volatile uint8_t *)((_frame + 927));
    r0 = r0 + r6;
    goto L0828975a;
L082898f8:
    r0 = *(volatile uint8_t *)((_frame + 924));
    r1 = *(volatile uint8_t *)((_frame + 925));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)((_frame + 926));
    r1 = *(volatile uint8_t *)((_frame + 927));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r0;
    goto L08289750;
L0828991e:
    r0 = *(volatile uint8_t *)((_frame + 924));
    r1 = *(volatile uint8_t *)((_frame + 925));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r0;
    goto L08289750;
L08289932:
    r3 = *(volatile uint8_t *)((_frame + 925));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289750;
L0828993c:
    r3 = *(volatile uint8_t *)((_frame + 924));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289750;
L0828994a:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    goto L08289750;
L08289950:
    r3 = *(volatile uint8_t *)((_frame + 925));
    if (r3 != 0) goto L0828995e;
L08289956:
    r0 = 0x03FFFFF1u;
L08289958:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828995e:
    r3 = *(volatile uint8_t *)((_frame + 924));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 927));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082899ec;
L08289972:
    r3 = *(volatile uint8_t *)((_frame + 926));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
L0828997e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 929));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289956;
L08289988:
    r3 = *(volatile uint8_t *)((_frame + 928));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 931));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289956;
L0828999c:
    r3 = *(volatile uint8_t *)((_frame + 930));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 933));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289956;
L082899b0:
    r3 = *(volatile uint8_t *)((_frame + 932));
    r0 = *(volatile uint8_t *)((_frame + 934));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    r1 = *(volatile uint8_t *)((_frame + 935));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r0 = r0 + r5;
    r0 = ext_0828bd74(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 937));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289750;
L082899d8:
    r0 = *(volatile uint8_t *)((_frame + 934));
    r1 = *(volatile uint8_t *)((_frame + 935));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r0;
    goto L08289750;
L082899ec:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828997e;
L082899f0:
    r0 = *(volatile uint8_t *)((_frame + 924));
    r1 = *(volatile uint8_t *)((_frame + 925));
    r0 = r0 + r6;
    r0 = r0 + r5;
    r0 = ext_0828bdd8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r0;
    goto L08289750;
L08289a04:
    r3 = *(volatile uint8_t *)((_frame + 924));
    r6 = r6 + r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r6));
    { int64_t _d = (int64_t)(r2) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000028u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289a42;
L08289a10:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 924)) = (uint8_t)r3;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08289a1e:
    r3 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08289750;
L08289a26:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + (r2 << 1)));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 << (r3 & 0xFFu);
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08289a1e;
L08289a42:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r6));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 926));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    goto L08289750;
L08289a5e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289640;
    return r0;
}
