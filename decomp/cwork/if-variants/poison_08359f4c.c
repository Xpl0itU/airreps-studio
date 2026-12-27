/*
 * app_fn_08359F4C -- S865 stock function at 0x08359F4C.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 36 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 6/6 (full).
 * Mechanism: promoted under the Task HM chain (see RESULTS-HM for the item census this record belongs to).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_08359f4c__08359f4c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083578e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358b82(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358c7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083591ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083591c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835946a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083594b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359504(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083595c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835973c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083598b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083599e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359a78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359be4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359d44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359d70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359f4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835aad0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e968(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ebb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083611f6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836143e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08362030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836248c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364244(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364b24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08359f4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08359f4c;
L08359f4c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0402445Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r6 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 212)) + 4);
    { int64_t _d = (int64_t)(r2) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000018u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08359fe2;
L08359f62:
    switch (r2) {
    case 0: goto L08359f98;
    case 1: goto L0835a3fe;
    case 2: goto L08359fe2;
    case 3: goto L08359fe2;
    case 4: goto L0835a002;
    case 5: goto L0835a498;
    case 6: goto L0835a084;
    case 7: goto L0835a2ca;
    case 8: goto L0835a2ca;
    case 9: goto L0835a170;
    case 10: goto L0835a2c6;
    case 11: goto L0835a2ca;
    case 12: goto L0835a2ca;
    case 13: goto L0835a8d8;
    case 14: goto L0835a8f0;
    case 15: goto L0835a626;
    case 16: goto L0835a710;
    case 17: goto L0835a710;
    case 18: goto L0835a710;
    case 19: goto L0835a710;
    case 20: goto L0835a52c;
    case 21: goto L0835a58e;
    case 22: goto L0835a626;
    case 23: goto L0835a8d8;
    case 24: goto L0835a8f0;
    default: return r0; }
L08359f98:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 579));
    { uint64_t _s = (uint64_t)(r0) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08359fe6;
L08359fa6:
    r0 = r4;
    r0 = ext_08359290(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0xA325u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08358c7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08359fde:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L08359fe2:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08359fe6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08359ff8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L08359ffc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = func_08359f4c(r0, r1, r2, r3);
    goto L08359fe2;
L0835a002:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 580));
    { uint64_t _s = (uint64_t)(r0) + (0x00000045u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000045u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a070;
L0835a010:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r6 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 188));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 500)) = (uint32_t)r2;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r3;
    r0 = ext_08358c7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x14245A60u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 268));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 272));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359fde;
L0835a070:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a084:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a10c;
L0835a08c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835a098:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    if (r3 == 0) goto L0835a0bc;
L0835a0a8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0xFFFFFFFFu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 216));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint16_t)r2;
L0835a0bc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r5 = sh_lsl(r3, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a116;
L0835a0c4:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x04298478u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    r0 = ext_083591c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 138));
    r0 = 0x2710u;
    r1 = r4 + 0x00000080u;
    r2 = r4 + 0x000000B0u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = (r3 >> 1) & 0x00000001u;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = r3 + 0x00000106u;
    r0 = r0 + r3;
    r0 = ext_08364244(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08364b24(r0, r1, r2, r3);
    goto L08359ffc;
L0835a10c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r3;
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a098;
L0835a116:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r3 & 0x00000010u);
    if (!fZ) goto L0835a144;
L0835a122:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    if (r2 != 0) goto L0835a138;
L0835a124:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x4808u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a138;
L0835a12c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x0BF6u;
L0835a130:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x083310D0u;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835a138:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359d70(r0, r1, r2, r3);
    goto L08359ffc;
L0835a144:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a138;
L0835a148:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x4828u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a138;
L0835a150:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x0BF8u;
    goto L0835a130;
L0835a170:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a2b0;
L0835a17a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    r3 = r3 & 0xFFFFu;
L0835a182:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    if (r3 == 0) goto L0835a19e;
L0835a18c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint16_t)r2;
L0835a19e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a1d8;
L0835a1a6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x04298478u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    r0 = ext_083591c0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359290(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x00000023u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08364b24(r0, r1, r2, r3);
L0835a1d8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r3 = (r3 & 0x00000011u);
    if (r3 == 0) goto L0835a23e;
L0835a1e2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    r0 = r6 + 0x0000006Cu;
    r0 = ext_0835e5b8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 172)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 138));
    r0 = 0x2710u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000000B0u;
    r1 = r4 + 0x00000080u;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0836143e(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = (r3 >> 1) & 0x00000001u;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = r3 + 0x00000106u;
    r0 = r0 + r3;
    r0 = ext_08364244(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359cc4(r0, r1, r2, r3);
L0835a23e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    if (r3 != 0) goto L0835a266;
L0835a244:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1032));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = sh_lsr(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 0) & 0x003FFFFFu;
    r3 = sh_lsl(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 16) & 0x0000FFFFu;
    r3 = (r3 & ~0x000007C0u) | ((r2 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint16_t)r3;
L0835a266:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08359fe2;
L0835a276:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r3 & 0x00000010u);
    if (!fZ) goto L0835a2b4;
L0835a282:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    if (r2 != 0) goto L0835a298;
L0835a284:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x4808u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a298;
L0835a28c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x0C47u;
L0835a290:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x083310D0u;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835a298:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359d70(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000010u;
    }
    if (!fZ) {
        r3 = 0x00000011u;
    }
    goto L08359ff8;
L0835a2b0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a182;
L0835a2b4:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a298;
L0835a2b8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x4828u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a298;
L0835a2c0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x0C49u;
    goto L0835a290;
L0835a2c6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a2ca:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a2f0;
L0835a2ce:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1032));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = sh_lsr(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 0) & 0x003FFFFFu;
    r3 = sh_lsl(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 16) & 0x0000FFFFu;
    r3 = (r3 & ~0x000007C0u) | ((r2 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint16_t)r3;
L0835a2f0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    if (r3 == 0) goto L0835a30e;
L0835a2f6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x060CDB49u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835a306:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L08359ffc;
L0835a30e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0835973c(r0, r1, r2, r3);
    r6 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a398;
L0835a31c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0835a398;
L0835a326:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x04024490u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a394;
L0835a33a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    if (r2 != 0) goto L0835a378;
L0835a340:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & 0x0000003Fu);
L0835a346:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    r0 = r4;
    r0 = ext_083591ae(r0, r1, r2, r3);
    goto L08359ffc;
L0835a378:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4);
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 458)) = (uint8_t)r2;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    goto L0835a346;
L0835a394:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a346;
L0835a398:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x040244A0u;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    if (!fZ) goto L0835a3cc;
L0835a3ae:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r1 & 0xFFu;
    r0 = r4;
    r0 = ext_083599e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r2;
    }
L0835a3cc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = func_08359f4c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    r0 = r4;
    r0 = ext_083591ae(r0, r1, r2, r3);
    goto L08359fe2;
L0835a3fe:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 579));
    { uint64_t _s = (uint64_t)(r0) + (0x00000053u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000053u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a454;
L0835a40c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x0000002Cu;
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_083594b4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_083595c0(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x00000027u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08362030(r0, r1, r2, r3);
    goto L08359fe2;
L0835a454:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r1 = 0x060CDB8Fu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r3 = 0x00000016u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a498:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0835946a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a51e;
L0835a4a6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 580));
    { uint64_t _s = (uint64_t)(r0) + (0x00000047u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000047u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a51e;
L0835a4b4:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = r6 + 0x00000034u;
    r0 = r4;
    r6 = 0xB0010000u;
    r0 = ext_083594b4(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 188));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 500)) = (uint32_t)r2;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r3;
    r0 = ext_08358c7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x14245A60u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 268));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 272));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359fde;
L0835a51e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a52c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000050u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_08359d14(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a578;
L0835a53c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r7 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 388)) = (uint32_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 101));
    { uint64_t _s = (uint64_t)(r2) + (0x0000002Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000002Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4 + 0x0000001Cu;
    r0 = ext_083611f6(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359620(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x00000027u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 420)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L08359fe2;
L0835a578:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r1 = 0x060CDBCAu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a306;
L0835a58e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08359d14(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a60a;
L0835a5a0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r6 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 388)) = (uint32_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 101));
    { uint64_t _s = (uint64_t)(r2) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4 + 0x0000001Cu;
    r0 = ext_083611f6(r0, r1, r2, r3);
    r3 = 0x14245FFCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L0835a604;
L0835a5c2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 456)) = (uint32_t)r3;
L0835a5c6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 500)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359fde;
L0835a604:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0835ebb8(r0, r1, r2, r3);
    goto L0835a5c6;
L0835a60a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r1 = 0x060CDC02u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a306;
L0835a626:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a6aa;
L0835a62e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1540));
L0835a634:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r2 = sh_lsl(r2, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835a6b8;
L0835a640:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a650;
L0835a644:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33));
    r7 = sh_lsl(r3, 0x0000001Cu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L0835a650;
L0835a64c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08359be4(r0, r1, r2, r3);
L0835a650:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a6cc;
L0835a658:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r2 = (r3 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a67a;
L0835a662:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    if (r3 == 0) goto L0835a67a;
L0835a668:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r0 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 216));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint16_t)r2;
L0835a67a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    if (r3 != 0) goto L0835a6c8;
L0835a680:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000017u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835a682:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r6 = sh_lsl(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a6d0;
L0835a68e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08359504(r0, r1, r2, r3);
L0835a694:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = func_08359f4c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r5 = sh_lsl(r3, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08359fe2;
L0835a6a2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08359cc4(r0, r1, r2, r3);
    goto L08359fe2;
L0835a6aa:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a634;
L0835a6b8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a650;
L0835a6bc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a650;
L0835a6c0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    goto L0835a650;
L0835a6c8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a682;
L0835a6cc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a682;
L0835a6d0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r3 & 0x00000010u);
    if (!fZ) goto L0835a6fe;
L0835a6dc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    if (r2 != 0) goto L0835a6f2;
L0835a6de:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x4808u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a6f2;
L0835a6e6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x0D77u;
L0835a6ea:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x083310D0u;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835a6f2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359d70(r0, r1, r2, r3);
    goto L0835a694;
L0835a6fe:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a6f2;
L0835a702:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x4828u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a6f2;
L0835a70a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x0D79u;
    goto L0835a6ea;
L0835a710:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a722;
L0835a714:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000016u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    }
L0835a722:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r3 = (r3 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a75a;
L0835a72e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1032));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = sh_lsr(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 0) & 0x003FFFFFu;
    r3 = sh_lsl(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 16) & 0x0000FFFFu;
    r3 = (r3 & ~0x000007C0u) | ((r2 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint16_t)r3;
L0835a750:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    if (r1 == 0) goto L0835a780;
L0835a756:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a75a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    goto L0835a750;
L0835a780:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_0835973c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a814;
L0835a78e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0835a814;
L0835a798:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x04024490u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a810;
L0835a7aa:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    if (r3 == 0) goto L0835a7c0;
L0835a7b0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835a7f2;
L0835a7b8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 348));
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835a7f2;
L0835a7c0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & 0x0000003Fu);
L0835a7c6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    r1 = r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    goto L08359ffc;
L0835a7f2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 458)) = (uint8_t)r3;
    r3 = 0x04024498u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    goto L0835a7c6;
L0835a810:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a7c6;
L0835a814:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a830;
L0835a81a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 72));
    if (r3 == 0) goto L0835a830;
L0835a81e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = (r2 & 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 229));
    }
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08362030(r0, r1, r2, r3);
L0835a830:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a84c;
L0835a83e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a892;
L0835a848:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    if (r3 != 0) goto L0835a8a0;
L0835a84c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x040244A0u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r6 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    if (fZ) goto L0835a8b6;
L0835a864:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = func_08359f4c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    goto L08359fe2;
L0835a892:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0835973c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a848;
L0835a89e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    goto L0835a84c;
L0835a8a0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x0000001Au;
    }
    if (fZ) {
        r3 = 0x00000019u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    goto L08359ffc;
L0835a8b6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r4 + 0x00000088u;
    r1 = r1 & 0xFFu;
    r0 = r4;
    r0 = ext_083599e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r2;
    }
    goto L0835a864;
L0835a8d8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_083598b8(r0, r1, r2, r3);
    if (r0 == 0) goto L0835a8f0;
L0835a8e0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000002u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r0 = ext_0835aad0(r0, r1, r2, r3);
    goto L08359fe2;
L0835a8f0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08346828(r0, r1, r2, r3);
    r3 = 0x04026C30u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r0) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Cu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a902;
L0835a8fe:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08358b38(r0, r1, r2, r3);
L0835a902:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08359ec4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r2 & 0x00000006u);
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a942;
L0835a912:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08358b82(r0, r1, r2, r3);
    if (r0 == 0) goto L0835a942;
L0835a91a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = sh_lsl(r2, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a962;
L0835a91e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    if (r3 == 0) goto L0835a95e;
L0835a924:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r5 = 0x0000003Eu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r0 = ext_0836248c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r3;
    r1 = r5;
L0835a93c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08358b58(r0, r1, r2, r3);
L0835a942:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08359fe2;
L0835a94a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = (r1 >> 1) & 0x00000001u;
    r0 = ext_083578e8(r0, r1, r2, r3);
    goto L08359fe2;
L0835a95e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a93c;
L0835a962:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x0802u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = (r2 | ~0x0000007Fu);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 230)) = (uint16_t)r3;
    goto L0835a942;
    return r0;
}
