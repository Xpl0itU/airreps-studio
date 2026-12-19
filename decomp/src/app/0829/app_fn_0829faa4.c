/*
 * app_fn_0829faa4 -- S865 stock function at 0x0829faa4.
 *
 * C conversion (Task FL, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FL run,
 * 2026-12-19): standard seeded differential PASS (127 cases);
 * generic directed corpora 147+96 compared (gen case 97
 * dropped under the Task FJ GEN_DROP never-comparable
 * evidence), zero failures; bespoke formed corpus 5
 * compared, zero failures; block coverage 55/55 (full).
 * Task FJ left this record at 47/55 with both of its
 * signatures convicted; the 8 remaining blocks were
 * callee-result arms and the r8 release cluster, closed
 * here by five formed cases (verify_ej
 * _cases_0829faa4_fl): ext_082abe38 -> 0 (release arm
 * 0x0829fb1c + shared exit 0x0829fb20), ext_082acbf2 -> 0
 * (assert arm 0x0829fb3a), ext_082acc18 -> 0 (assert arm
 * 0x0829fb62), and the cluster cases, which set the flag
 * byte at 0x142423d1 to 0x02 and form the 0x0829fc6c
 * gate chain ([0x14242dcc] -> [P1 + 0x64] -> byte
 * [P2 + 0x260] = 1) so ext_0829b5b2's modelled returns
 * drive r8 through 0x0829fc94 / 0x0829fc9a / 0x0829fca0
 * and 0x0829fcac. The two assert arms call the fatal
 * handler 0x08267dd4, abstracted identically on both
 * sides in this function's chain.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b8f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829bf3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082a1248(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abe38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082acbf2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082acc18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb97a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d09dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0a50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0829faa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0829faa4;
L0829faa4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r0 = r3;
    s17 = r3;
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    if (r0 != 0) goto L0829fad6;
L0829faca:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x0712u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829fad6:
    r4 = 0x14242DCCu;
    r2 = *(volatile uint32_t *)((_frame + 960));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829faec;
L0829fae0:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x0713u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829faec:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDD2u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    s16 = r0;
    if (r0 != 0) goto L0829fb08;
L0829fafc:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829fafe:
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829fb08:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    { uint64_t _s = (uint64_t)(r0) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = (r1 | 0x00000060u);
    r0 = ext_082abe38(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    if (r0 != 0) goto L0829fb26;
L0829fb1c:
    r0 = s16;
L0829fb20:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L0829fafc;
L0829fb26:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r7 = r7 + r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fc36;
L0829fb32:
    r0 = ext_082acbf2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    if (r0 != 0) goto L0829fb46;
L0829fb3a:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x0747u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829fb46:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = r0 + r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    r10 = r0 + 0x00000004u;
L0829fb54:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    if (r6 == 0) goto L0829fba4;
L0829fb58:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082acc18(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L0829fb6e;
L0829fb62:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x0753u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829fb6e:
    r2 = 0x14242404u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2052));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 424));
    r3 = r3 + r6;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 114));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2052));
    r1 = 0x060C4117u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 114));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829fba4:
    r9 = 0x00000000u;
    r5 = 0x14242DCCu;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r9;
    r8 = r9;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r9;
L0829fbb4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r4 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829fc3c;
L0829fbbe:
    r8 = 0x14242404u;
    r9 = 0x0605A945u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829fbc8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r4 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829fdda;
L0829fbd2:
    if (r2 != 0) goto L0829fbdc;
L0829fbd4:
    r1 = 0x0605A8F8u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829fbdc:
    r2 = 0x14242404u;
    r4 = 0x14242DCCu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = s16;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2052)) = (uint32_t)r3;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 948));
    r0 = ext_082abc2c(r0, r1, r2, r3);
    if (r6 == 0) goto L0829fc00;
L0829fbfa:
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
L0829fc00:
    r0 = *(volatile uint32_t *)((_frame + 968));
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = 0x00000081u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r3 = 0x14245373u;
    r2 = *(volatile uint32_t *)((_frame + 960));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = 0x142465FDu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)((_frame + 960));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 912));
    r3 = (r3 & ~0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 912)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_081fd28a(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 952));
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    goto L0829fafe;
L0829fc36:
    r10 = r0;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    goto L0829fb54;
L0829fc3c:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0829fc6c;
L0829fc44:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fafc;
L0829fc58:
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C4160u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L0829fc6c:
    r3 = r5 + sh_lsl(r4, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 608));
    if (r3 == 0) goto L0829fce0;
L0829fc78:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    if (r0 == 0) goto L0829fca4;
L0829fc88:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000001Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    if (r0 != 0) goto L0829fce0;
L0829fc94:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fca0;
L0829fc9a:
    r0 = r8;
    r0 = ext_08309150(r0, r1, r2, r3);
L0829fca0:
    r0 = *(volatile uint32_t *)((_frame + 956));
    goto L0829fb20;
L0829fca4:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fafc;
L0829fcac:
    r0 = r8;
    goto L0829fb20;
L0829fce0:
    r11 = r4 + 0x00000018u;
    r3 = r5 + sh_lsl(r11, 2u);
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint8_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_082d09dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 128));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829fd0a;
L0829fd06:
    r0 = ext_082bb97a(r0, r1, r2, r3);
L0829fd0a:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0829fd2c;
L0829fd12:
    r11 = r5 + sh_lsl(r11, 2u);
    r0 = r8;
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829bf3e(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 598)) = (uint8_t)r3;
    r0 = ext_082bb994(r0, r1, r2, r3);
L0829fd2c:
    r3 = r5 + sh_lsl(r4, 2u);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 608));
    if (r3 == 0) goto L0829fd40;
L0829fd38:
    r2 = *(volatile uint32_t *)((_frame + 964));
    r1 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_082a1248(r0, r1, r2, r3);
L0829fd40:
    r1 = (r9 & 0x000000FFu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829fdaa;
L0829fd46:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684));
    if (r3 == 0) goto L0829fd60;
L0829fd4e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    if (r2 == 0) goto L0829fd60;
L0829fd52:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 684)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684)) = (uint32_t)r1;
L0829fd60:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = 0x14242F14u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r2;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r11 = r7 + r4;
    r0 = s17;
    r0 = ext_082d0a50(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 680)) = (uint32_t)r1;
    r0 = r0 + r2;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = 0x00000061u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0829fdaa;
L0829fd9c:
    r3 = 0x14208ADCu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b8f4(r0, r1, r2, r3);
L0829fdaa:
    { uint64_t _s = (uint64_t)(r4) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r5 + sh_lsl(r4, 2u);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 2)) = (uint8_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = r10 + 0x00000003u;
    r1 = r1 + r2;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r10 = r10 + 0x00000009u;
    r9 = r9 + 0x00000001u;
    goto L0829fbb4;
L0829fdda:
    r4 = r4 + r7;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r3 == 0) goto L0829fdfc;
L0829fde0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 2052));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 2052));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = ext_082d09dc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829fdfc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829fbc8;
    return r0;
}
