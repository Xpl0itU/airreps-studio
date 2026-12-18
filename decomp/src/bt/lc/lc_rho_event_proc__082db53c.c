/*
 * lc_rho_event_proc__082db53c - S865 CM4 image, flash 0x082DB53C.
 *
 * Converted from assembly to C under the no-assembly rule
 * (maintainer, 2026-12-14): accepted on behavioural equivalence
 * on the differential runner, not byte identity.
 *
 * Proof (Task DN, 2026-12-15; runner
 * decomp/cwork/tools/verify_dn.py, results
 * decomp/cwork/adjudication-dn.json):
 * converted at the CO-extended span (968 bytes; the 184-byte ledger extent truncates the TBH case bodies). 128-case VMA differential PASS at that span; directed matrix 22/22 PASS (state byte 0-4 + out-of-range, object-field profiles, callee-return variants incl. both fatal-stub log paths); block coverage 41/41.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dabdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e5310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308be0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a370(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_rho_event_proc__082db53c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082db53c;
L082db53c:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04025B98u;
    r6 = 0x0402445Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082db5f0;
L082db556:
    switch (r3) {
    case 0: goto L082db564;
    case 1: goto L082db5f4;
    case 2: goto L082db6ac;
    case 3: goto L082db7bc;
    case 4: goto L082db868;
    default: return r0; }
L082db564:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x04024486u;
    r8 = 0xB0010000u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r7;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0402448Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14245C59u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_08309d50(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 388)) = (uint32_t)r9;
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db5d2;
L082db59a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436));
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db5d2:
    r2 = 0xB0010000u;
    r3 = 0x000000E3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 416)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 420)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    if (r2 == 0) goto L082db5ec;
L082db5ea:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082db5ec:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint8_t)r3;
L082db5f0:
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082db5f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db61a;
L082db5fa:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db61a:
    r3 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 & 0xFFFFu;
    r0 = r4;
    r0 = ext_082dabdc(r0, r1, r2, r3);
    if (r0 == 0) goto L082db668;
L082db62e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    r0 = (r0 & 0x00000060u);
    r7 = (r3 | r0);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db668;
L082db63c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768));
    if (r0 == 0) goto L082db64a;
L082db642:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768)) = (uint32_t)r7;
L082db64a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 783)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 785)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 772)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 779)) = (uint8_t)r3;
L082db662:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r3;
    goto L082db5f0;
L082db668:
    r0 = ext_08309d50(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db69c;
L082db672:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db69c:
    r3 = 0xB0010000u;
    r2 = 0x000000EBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    goto L082db5ea;
L082db6ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db6ee;
L082db6b2:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db6ee:
    r3 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r1 & 0xFFFFu;
    r0 = r4;
    r0 = ext_082dabdc(r0, r1, r2, r3);
    r2 = sh_lsl(r0, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082db722;
L082db704:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    if (r4 != 0) goto L082db722;
L082db70a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768));
    if (r0 == 0) goto L082db718;
L082db710:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768)) = (uint32_t)r4;
L082db718:
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    goto L082db64a;
L082db722:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db662;
L082db72a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = 0x14242F09u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x14242F0Fu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x14245C98u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r7 = 0x04297350u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 968)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r0 = ext_0830a370(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082db76a;
L082db75e:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0A4Eu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082db76a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r4)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r0) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r1;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & 0x000000FCu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 812));
    r1 = (r1 & 0x00000003u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
    r3 = 0x00000024u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    r3 = 0xB0010000u;
    r2 = 0x0429770Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 960)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = (uint32_t)r2;
    r2 = 0x0000006Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36)) = (uint32_t)r4;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db5ec;
L082db7bc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r0 = ext_08309150(r0, r1, r2, r3);
    r1 = 0x04297350u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db810;
L082db7d0:
    r3 = 0xB0010000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r0 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 967));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 967)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x000003BCu;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db810:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r1 = 0x0271u;
    r2 = (r2 & ~0x00000FFFu) | ((r1 << 0) & 0x00000FFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = 0x000000E7u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db5ec;
L082db868:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082db88e;
L082db86e:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db88e:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04024486u;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x0402448Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14245C59u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r2 &= ~0x00000FFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r1 = 0x1831u;
    _res = (r1 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db8fe;
L082db8c4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082db8fe;
L082db8cc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 781)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 772)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 785)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d30(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082db8f6;
L082db8ea:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0AA7u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082db8f6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082e5310(r0, r1, r2, r3);
L082db8fe:
    r0 = ext_08309650(r0, r1, r2, r3);
    goto L082db662;
    return r0;
}
