/*
 * app_fn_0828a3dc -- S865 stock function at 0x0828a3dc (ledger extent 98 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): unit adjudicated whole at span 2256 (unit start 0x0828a3dc): standard 128-case seeded differential PASS, generic directed corpora 244 compared zero failures, bespoke corpus zero failures (the head TBH on (a1-1) with 12 cases, the word-table jump at 0x0828a458 (34 entries, sim wtab support added this tranche), and the three deeper TBHs steered via callee sequence models, a callee write model for the frame halfword, and object field pokes; 94 bespoke cases); block coverage 131/131.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ecc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288a2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bf78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bf88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bfb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0828a3dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0828a3dc;
L0828a3dc:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = r0;
    r7 = r2;
    { int64_t _d = (int64_t)(r1) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Bu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a434;
L0828a3ec:
    switch (r1) {
    case 0: goto L0828a408;
    case 1: goto L0828a428;
    case 2: goto L0828a43e;
    case 3: goto L0828a94e;
    case 4: goto L0828a9c6;
    case 5: goto L0828a9e2;
    case 6: goto L0828a9ec;
    case 7: goto L0828aa96;
    case 8: goto L0828aabe;
    case 9: goto L0828aac8;
    case 10: goto L0828aae2;
    case 11: goto L0828aaea;
    default: return r0; }
L0828a408:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r4;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 852)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r0;
    r0 = 0x30000004u;
    *(volatile uint8_t *)((_frame + 860)) = (uint8_t)r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = r4;
L0828a422:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828a436;
L0828a428:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = 0x30000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a430:
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828a434:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a436:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828a43e:
    r0 = ext_0828ca00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    if (!fZ) goto L0828a7b8;
L0828a44a:
    r4 = r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a436;
L0828a450:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000021u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a434;
L0828a456:
    r1 = 0x0828a45cu;
    switch (r2) {
    case 0: goto L0828a6c6;
    case 1: goto L0828a434;
    case 2: goto L0828a670;
    case 3: goto L0828a434;
    case 4: goto L0828a434;
    case 5: goto L0828a74c;
    case 6: goto L0828a6dc;
    case 7: goto L0828a4e4;
    case 8: goto L0828a434;
    case 9: goto L0828a434;
    case 10: goto L0828a434;
    case 11: goto L0828a434;
    case 12: goto L0828a434;
    case 13: goto L0828a434;
    case 14: goto L0828a4f8;
    case 15: goto L0828a510;
    case 16: goto L0828a51a;
    case 17: goto L0828a53c;
    case 18: goto L0828a546;
    case 19: goto L0828a550;
    case 20: goto L0828a434;
    case 21: goto L0828a55a;
    case 22: goto L0828a56c;
    case 23: goto L0828a57e;
    case 24: goto L0828a588;
    case 25: goto L0828a5a0;
    case 26: goto L0828a5b8;
    case 27: goto L0828a532;
    case 28: goto L0828a5d0;
    case 29: goto L0828a5da;
    case 30: goto L0828a61e;
    case 31: goto L0828a636;
    case 32: goto L0828a64e;
    case 33: goto L0828a6ae;
    default: return r0; }
L0828a4e4:
    *(volatile uint16_t *)((_frame + 858)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000002Du;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a4f8:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000001Fu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a510:
    r0 = 0x30000020u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a51a:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000021u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a532:
    r0 = 0x3000002Bu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a53c:
    r0 = 0x30000022u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a546:
    r0 = 0x30000023u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a550:
    r0 = 0x30000024u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a55a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x30000025u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a56c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x30000026u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a57e:
    r0 = 0x30000027u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a588:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000028u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5a0:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000029u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5b8:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000002Au;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5d0:
    r0 = 0x3000002Cu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5da:
    r8 = 0x3000001Eu;
    *(volatile uint32_t *)((_frame + 852)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r7 + 0x00000009u;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a5ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0828a600;
L0828a5f0:
    r3 = 0x02FFu;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r3;
L0828a5f8:
    r0 = 0x3000001Eu;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a600:
    r3 = r6 << (r4 & 0xFFu);
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    *(volatile uint8_t *)((_frame + 857)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_081fd558(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0828a5ea;
L0828a61e:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000016u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a636:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000017u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a64e:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    if (r0 == 0) goto L0828a66a;
L0828a662:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
L0828a66a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a7b0;
L0828a670:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 852)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Eu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a434;
L0828a696:
    r0 = 0x0832D717u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a434;
L0828a6ae:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000015u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a6c6:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a436;
L0828a6ce:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x3000001Bu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a6dc:
    *(volatile uint16_t *)((_frame + 858)) = (uint16_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 857)) = (uint8_t)r3;
    goto L0828a5f8;
L0828a74c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x00000088u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000048u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 812)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r4;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 848));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 844));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 840));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 836));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 832));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r4 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r3 = *(volatile uint32_t *)((_frame + 828));
    r2 = 0x0832D71Eu;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 824));
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000018u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a7b0:
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a9de;
L0828a7b8:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r1;
    r4 = r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a436;
L0828a7c4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a84c;
L0828a7ca:
    switch (r2) {
    case 0: goto L0828a93a;
    case 1: goto L0828a7d8;
    case 2: goto L0828a846;
    case 3: goto L0828a84c;
    case 4: goto L0828a86c;
    case 5: goto L0828a8c8;
    case 6: goto L0828a910;
    case 7: goto L0828a84c;
    case 8: goto L0828a92e;
    default: return r0; }
L0828a7d8:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 812)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r4;
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    r1 = r4;
    r6 = r0;
    r0 = 0x30000008u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 820)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r4;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 852));
    r2 = 0x0832D739u;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
L0828a81c:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = ext_0828bfb4(r0, r1, r2, r3);
L0828a83a:
    if (r4 == 0) goto L0828a84c;
L0828a83c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    goto L0828a84c;
L0828a846:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58)) = (uint8_t)r3;
L0828a84c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000018u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a436;
L0828a862:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000001u);
L0828a868:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    goto L0828a436;
L0828a86c:
    r0 = r5;
    *(volatile uint32_t *)((_frame + 852)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r1;
    r0 = ext_08285ecc(r0, r1, r2, r3);
    r8 = 0x0832D742u;
    r6 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0 - 0x00000004u;
L0828a882:
    r7 = r4 + r8;
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r7;
    if ((fC && !fZ)) goto L0828a8ae;
L0828a894:
    r0 = 0x0832D742u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0828a89c:
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    goto L0828a83a;
L0828a8ae:
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r9;
    r0 = ext_0828c988(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a882;
L0828a8c0:
    r3 = *(volatile uint16_t *)((_frame + 856));
    r4 = r4 + r3;
    goto L0828a882;
L0828a8c8:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 820)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r3;
    r6 = r0;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 880));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 872));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 868));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 864));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r2 = 0x0832D71Eu;
    r3 = *(volatile uint32_t *)((_frame + 856));
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L0828a81c;
L0828a910:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 858)) = (uint16_t)r1;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000001Eu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 857)) = (uint8_t)r3;
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828a84c;
L0828a92e:
    r0 = 0x0832D7C3u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    goto L0828a89c;
L0828a93a:
    r0 = 0x0830E857u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a7b0;
L0828a94e:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a9c2;
L0828a96a:
    switch (r0) {
    case 0: goto L0828a976;
    case 1: goto L0828a98a;
    case 2: goto L0828a98e;
    case 3: goto L0828a992;
    case 4: goto L0828a996;
    case 5: goto L0828a9a8;
    case 6: goto L0828a9ba;
    case 7: goto L0828a9be;
    default: return r0; }
L0828a976:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = sh_lsl(r3, 0x00000018u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a98a;
L0828a97c:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = sh_lsl(r3, 0x00000016u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a98a;
L0828a984:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a986:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    goto L0828a434;
L0828a98a:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a98e:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a992:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a996:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9aa;
L0828a99c:
    r2 = *(volatile uint16_t *)((_frame + 852));
    r6 = sh_lsl(r2, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9aa;
L0828a9a4:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9a8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
L0828a9aa:
    r5 = sh_lsl(r3, 0x00000017u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9c2;
L0828a9ae:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r4 = sh_lsl(r3, 0x00000015u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9c2;
L0828a9b6:
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9ba:
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9be:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9c2:
    r4 = 0x03FFFFF1u;
    goto L0828a436;
L0828a9c6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = 0x30000003u;
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r1;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
L0828a9da:
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828a9de:
    r4 = r0;
    goto L0828a436;
L0828a9e2:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x30000005u;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    goto L0828a9da;
L0828a9ec:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    if (r3 != 0) goto L0828aa1a;
L0828aa02:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = sh_lsl(r3, 0x00000018u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0828aa50;
L0828aa08:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a66a;
L0828aa12:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    goto L0828a66a;
L0828aa1a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r0 = ext_08288a2c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828aa02;
L0828aa24:
    goto L0828aa08;
L0828aa50:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = sh_lsl(r3, 0x00000016u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828aa08;
L0828aa58:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)((_frame + 855));
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58));
    r0 = 0x0832D710u;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0832D717u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r0 = r3;
    }
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a436;
L0828aa8e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000004u);
    goto L0828a868;
L0828aa96:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59));
    if (r3 != 0) goto L0828aaac;
L0828aaa6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59)) = (uint8_t)r3;
L0828aaac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    r0 = 0x30000006u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828aabe:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x30000007u;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    goto L0828a430;
L0828aac8:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r4;
    r0 = 0x3000001Au;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = r4;
    goto L0828a422;
L0828aae2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59)) = (uint8_t)r3;
    goto L0828a434;
L0828aaea:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    if (fZ) goto L0828ac88;
L0828aaf8:
    r0 = r5;
    *(volatile uint32_t *)((_frame + 812)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r3;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Au)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828ab18;
L0828ab08:
    switch (r0) {
    case 0: goto L0828ab8c;
    case 1: goto L0828ab18;
    case 2: goto L0828abe4;
    case 3: goto L0828ac32;
    case 4: goto L0828ab18;
    case 5: goto L0828ac7e;
    case 6: goto L0828ab18;
    case 7: goto L0828ab18;
    case 8: goto L0828ab18;
    case 9: goto L0828ab18;
    case 10: goto L0828ab48;
    default: return r0; }
L0828ab18:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828ab1a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & ~0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
L0828ab22:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828ac8c;
L0828ab2a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828abda;
L0828ab3e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & ~0x00000001u);
L0828ab44:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    goto L0828abda;
L0828ab48:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 820)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r3;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 855));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58));
    r0 = 0x0832D710u;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0832D717u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r0 = r3;
    }
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
L0828ab80:
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    goto L0828abd6;
L0828ab8c:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 820)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r3;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r2 = 0x0832D739u;
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
L0828abc6:
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = ext_0828bfb4(r0, r1, r2, r3);
L0828abd6:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828ab1a;
L0828abda:
    r0 = 0x3000002Eu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000018u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a422;
L0828abe4:
    r0 = r5;
    r0 = ext_08285ecc(r0, r1, r2, r3);
    r8 = 0x0832D742u;
    r6 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0 - 0x00000004u;
L0828abf6:
    r7 = r4 + r8;
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r7;
    if ((fC && !fZ)) goto L0828ac18;
L0828ac08:
    r0 = 0x0832D742u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0828ac10:
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    goto L0828ab80;
L0828ac18:
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r9;
    r0 = ext_0828c988(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828abf6;
L0828ac2a:
    r3 = *(volatile uint16_t *)((_frame + 816));
    r4 = r4 + r3;
    goto L0828abf6;
L0828ac32:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r6 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 880));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 872));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 868));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 864));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 860));
    r2 = 0x0832D71Eu;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 856));
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r0;
    goto L0828abc6;
L0828ac7e:
    r0 = 0x0832D7C3u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    goto L0828ac10;
L0828ac88:
    r4 = r0;
    goto L0828ab22;
L0828ac8c:
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828abda;
L0828ac90:
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828abda;
L0828aca4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & ~0x00000002u);
    goto L0828ab44;
    return r0;
}
