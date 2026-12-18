/*
 * lc_rho_state_proc__082db0b4 -- S865 stock function at 0x082db0b4 (ledger extent 320 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dq.py, 2026-12-15): standard 128-case seeded differential PASS (earlier tranches) at span 1106; generic directed corpora 244 compared, zero failures; bespoke corpus (11 cases: per-state cases over the TBH state byte at [G5+0x20] with the G4/G5 structs and the [G4+0x22c] sub-object poked to scratch: state 0 flag/list/object variants, state 1 cleanup chain, state 2 byte[G4] == 0xff, state 3, and state 4's object-chain paths incl. the byte the 0x082db436 block stores into the pool global at 0x082db520 steered to 0x87 and 0x41 at its source. The 0xB0010000 register block is pre-mapped as a seeded window for these runs (identical setup both sides)) zero failures; block coverage 61/61.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5294(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d9670(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d96c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dabdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e52fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308be0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309670(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_rho_state_proc__082db0b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082db0b4;
L082db0b4:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r5 = 0x0402445Cu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082db1ee;
L082db0cc:
    switch (r3) {
    case 0: goto L082db0da;
    case 1: goto L082db294;
    case 2: goto L082db20a;
    case 3: goto L082db33e;
    case 4: goto L082db390;
    default: return r0; }
L082db0da:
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
    r9 = 0x0429770Cu;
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
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    if (r3 == 0) goto L082db130;
L082db114:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436));
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db130:
    r3 = 0xB0010000u;
    r2 = 0x000000E3u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    if (r2 != 0) goto L082db194;
L082db144:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764));
    if (r3 == 0) goto L082db194;
L082db14a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812));
    r2 = r2 + r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r2 = (r2 & 0x000000FCu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812));
    r1 = (r1 & 0x00000003u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    if (r2 != 0) goto L082db194;
L082db182:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db194;
L082db188:
    r0 = ext_082d5294(r0, r1, r2, r3);
    r0 = sh_lsl(r0, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783)) = (uint8_t)r7;
    }
L082db194:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db206;
L082db19c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783));
    if (r1 == 0) goto L082db1f4;
L082db1a2:
    r3 = 0x14208B88u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 38));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint16_t)r3;
L082db1ac:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    r3 = 0x03FDu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = 0x03C1u;
    }
    if (_itfZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint16_t)r3;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = 0x14245CB0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = 0x04297350u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 960)) = (uint32_t)r2;
    r4 = 0x00000060u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082db1da:
    r0 = r4;
    r0 = ext_082d9670(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r4;
L082db1ee:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082db1f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    if (r3 == 0) goto L082db202;
L082db1fa:
    r0 = r6;
    r0 = ext_082d96c8(r0, r1, r2, r3);
    goto L082db1ac;
L082db202:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db1fa;
L082db206:
    r4 = 0x00000010u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db1da;
L082db20a:
    r8 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 1536));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r1 & 0xFFFFu;
    r0 = r6;
    r0 = ext_082dabdc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L082db244;
L082db226:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 800));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436));
    r1 = 0x0429770Cu;
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db244:
    r0 = ext_08309650(r0, r1, r2, r3);
    r0 = ext_08308ec0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000000FFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db26c;
L082db250:
    r3 = 0x000001B4u;
    r4 = r3 * r7 + r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 == 0) goto L082db26c;
L082db260:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 33));
    if (r3 == 0) goto L082db26c;
L082db266:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L082db1ee;
L082db26c:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r1 = 0x04E2u;
    r2 = (r2 & ~0x00000FFFu) | ((r1 << 0) & 0x00000FFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = 0x000000EBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r2;
    goto L082db1ee;
L082db294:
    r3 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r1 = sh_lsl(r1, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 &= ~0x00000FFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    if (!fN) goto L082db2fc;
L082db2aa:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781));
    if (r6 != 0) goto L082db2fc;
L082db2b0:
    r2 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CE5DEu;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x14208C30u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    if (r0 == 0) goto L082db2ce;
L082db2c6:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r6;
L082db2ce:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 768));
    if (r0 == 0) goto L082db2de;
L082db2d4:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 768)) = (uint32_t)r3;
L082db2de:
    r0 = ext_08309650(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 785)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 779)) = (uint8_t)r3;
    goto L082db266;
L082db2fc:
    r0 = ext_08309650(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x14242F09u;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x14242F0Fu;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r3 = 0x04297350u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 968)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    r2 = 0xB0010000u;
    r3 = (r3 | 0x0000000Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 416)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 420)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082db338:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    goto L082db1ee;
L082db33e:
    r3 = 0x04297350u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 960)) = (uint32_t)r2;
    r3 = 0xB0010000u;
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
    goto L082db338;
L082db390:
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
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r0 = 0x1831u;
    _res = (r0 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 & 0xFFFFu;
    r8 = r8 & 0xFFFFu;
    if (fZ) goto L082db46a;
L082db3cc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db46a;
L082db3d4:
    r2 = sh_lsl(r1, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082db426;
L082db3d8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = 0x4004u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db426;
L082db3e4:
    r0 = ext_08309670(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r3 = (r3 & 0x00000003u);
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    if (!fZ) goto L082db426;
L082db3f4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    if (r3 == 0) goto L082db426;
L082db3f8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x04297350u;
    r2 = 0x00000000u;
    if (!fZ) goto L082db486;
L082db40a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 969)) = (uint8_t)r2;
    r0 = r6;
    r0 = ext_08309bf0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db426;
L082db41e:
    r2 = 0x14245C9Bu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
L082db426:
    _res = (r8 & 0x00000100u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db46a;
L082db42c:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db446;
L082db436:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r3 + r6;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = 0x14208C30u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783)) = (uint8_t)r3;
L082db446:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082db4ac;
L082db44e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06058860u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
L082db46a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781));
    if (r3 == 0) goto L082db480;
L082db470:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
L082db480:
    r0 = ext_08309650(r0, r1, r2, r3);
    goto L082db266;
L082db486:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 969)) = (uint8_t)r2;
    r0 = ext_08309150(r0, r1, r2, r3);
    r2 = 0x14245C9Au;
    r1 = 0x060CE625u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082db426;
L082db4ac:
    r7 = 0x14208C30u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db4d8;
L082db4b4:
    r1 = 0x06058832u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
L082db4c4:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r3;
    goto L082db46a;
L082db4d8:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082db4c4;
L082db4de:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d30(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082db4fc;
L082db4f0:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x08CAu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082db4fc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082e52fc(r0, r1, r2, r3);
    goto L082db4c4;
    return r0;
}
