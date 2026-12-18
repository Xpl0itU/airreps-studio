/*
 * profile_state_dispatch__08291f68 - S865 CM4 image, flash 0x08291F68.
 *
 * Converted from assembly to C under the no-assembly rule
 * (maintainer, 2026-12-14): accepted on behavioural equivalence
 * on the differential runner, not byte identity.
 *
 * Proof (Task DN, 2026-12-15; runner
 * decomp/cwork/tools/verify_dn.py, results
 * decomp/cwork/adjudication-dn.json):
 * converted at the CO-extended span (666 bytes; the 134-byte ledger extent truncates the TBB case bodies). 128-case VMA differential PASS at that span (124 comparable); directed matrix 174/174 PASS (message types 0-9, callee-return models, object bit-field variants, the chained byte dispatch 0x00/0x30/0x31/0x7c/other, the [arg1+4]==4 error path); block coverage 45/45.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279ea2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082917a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082917d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082917ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08292a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082934ac(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t profile_state_dispatch__08291f68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08291f68;
L08291f68:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r5 = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 = 0x0603275Bu;
    r4 = r0;
    r9 = r2;
    r0 = 0x0830F7E3u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08291fe6;
L08291f8c:
    switch (r3) {
    case 0: goto L0829206c;
    case 1: goto L08291f98;
    case 2: goto L08292088;
    case 3: goto L082920f6;
    case 4: goto L08291fe6;
    case 5: goto L08291fe6;
    case 6: goto L08291fe6;
    case 7: goto L082920ca;
    default: return r0; }
L08291f98:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r3 != 0) goto L08291fee;
L08291f9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
L08291faa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = (r3 >> 3) & 0x0000001Fu;
    r2 = (r2 & 0x0000001Bu);
    r3 = (r3 & ~0x000000F8u) | ((r2 << 3) & 0x000000F8u);
    r6 = r4 + 0x00000048u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r0 = r6;
    r0 = ext_082917a8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08292062;
L08291fce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r3 &= ~0x00000007u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint8_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r1 == 0) goto L08292010;
L08291fde:
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
L08291fe0:
    r0 = 0x38000020u;
L08291fe2:
    r0 = ext_081fd558(r0, r1, r2, r3);
L08291fe6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08291fee:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291faa;
L08291ff2:
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r1 = 0x08292341u;
    r0 = ext_08283d60(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291faa;
L08292004:
    r1 = 0x060339E1u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08291faa;
L08292010:
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r7 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x38000003u;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r6;
    r0 = ext_082914b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08292044;
L08292030:
    r2 = 0x0832DFC7u;
    r1 = r4;
    r3 = 0x00000250u;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = r5;
    goto L08291fe0;
L08292044:
    r0 = r6;
    r0 = ext_082914a8(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291fe6;
L08292050:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291fe6;
L08292056:
    r0 = r6;
    r0 = ext_08279ea2(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = r4;
    goto L08291fe0;
L08292062:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x38000000u;
    goto L08291fe2;
L0829206c:
    if (r4 != 0) goto L08292076;
L0829206e:
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08279f18(r0, r1, r2, r3);
L08292076:
    r0 = r4;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x38000001u;
    goto L08291fe2;
L08292088:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r1 = 0x0603275Bu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r3 = sh_lsr(r3, 0x00000003u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r1 = sh_lsl(r3, 0x0000001Au);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r3 >> (0x00000003u & 0xFFu);
    if (!fN) goto L082920c2;
L082920a8:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r2 = (r2 & 0x0000001Bu);
    r3 = (r3 & ~0x000000F8u) | ((r2 << 3) & 0x000000F8u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r1 = (r1 & 0x0000000Fu);
    r0 = r4;
    r0 = ext_08291984(r0, r1, r2, r3);
L082920c2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = 0x38000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    goto L08291fe2;
L082920ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08291fe6;
L082920d2:
    r0 = r4 + 0x00000038u;
    r0 = ext_08281c04(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = (r3 >> 3) & 0x0000001Fu;
    r2 = (r2 & 0x0000001Du);
    r3 = (r3 & ~0x000000F8u) | ((r2 << 3) & 0x000000F8u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_08279ea2(r0, r1, r2, r3);
    goto L08291fe6;
L082920f6:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r6 = r7 + r8;
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r2 = r9;
    r0 = r5;
    if (!fZ) goto L0829219a;
L0829210c:
    r0 = ext_082917ec(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0829211e;
L08292114:
    r1 = 0x0603399Du;
L08292116:
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L08291fe6;
L0829211e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000007Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08292188;
L08292124:
    r1 = r10;
    r0 = r4;
    r0 = ext_08291984(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r8));
    r0 = ext_082917d0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r3 = (r3 >> 0) & 0x0000007Fu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r5 = r0;
    r3 = (r3 >> 7) & 0x00000001u;
    r0 = r4;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r0 = ext_0827a060(r0, r1, r2, r3);
    r4 = sh_lsl(r0, 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r4 = (r4 & 0x00FF0000u);
    r0 = (r0 & 0x0000007Fu);
    r4 = (r4 | sh_lsl(r0, 8u));
    r4 = (r4 | 0x39000000u);
    r4 = (r4 | 0x0000007Cu);
    r0 = r4;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r8));
    r1 = 0x06033BD4u;
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000004u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = r5;
    goto L08291fe2;
L08292188:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291fe6;
L0829218e:
    r2 = r10;
    r1 = r6;
    r0 = r4;
    r0 = ext_08292a30(r0, r1, r2, r3);
    goto L08291fe6;
L0829219a:
    r0 = ext_082917ec(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L082921a6;
L082921a2:
    r1 = 0x06033959u;
    goto L08292116;
L082921a6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000007Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082921d8;
L082921ac:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r1 = 0x06033B89u;
    r0 = 0x0830F7E3u;
    r2 = (r3 >> 0) & 0x0000007Fu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r2 = (r2 >> 7) & 0x00000001u;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r2;
    r3 = (r3 & 0x0000007Fu);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000010u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08291fe2;
L082921d8:
    if (r3 != 0) goto L082921e4;
L082921da:
    r1 = r6;
    r0 = r4;
    r0 = ext_082934ac(r0, r1, r2, r3);
    goto L08291fe6;
L082921e4:
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082921f2;
L082921e8:
    r1 = r6;
    r0 = r4;
    r0 = ext_08291e18(r0, r1, r2, r3);
    goto L08291fe6;
L082921f2:
    { int64_t _d = (int64_t)(r3) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000031u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291fe6;
L082921f8:
    r1 = r6;
    r0 = r4;
    r0 = ext_08291ed0(r0, r1, r2, r3);
    goto L08291fe6;
    return r0;
}
