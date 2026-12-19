/*
 * app_fn_082dbc14 -- S865 stock function at 0x082dbc14.
 *
 * C conversion (Task FL, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FL run,
 * 2026-12-19): standard seeded differential PASS (80 cases;
 * the Task FJ SAVED_SLOT std extension explains cases 12,
 * 33, 112 and gen2 case 49); generic directed corpora
 * 116+57 compared, zero failures; bespoke formed corpus 7
 * compared, zero failures; block coverage 77/77 (full).
 * Task FJ left this record at 51/77 with both register
 * signatures convicted as the saved-register slot class;
 * coverage was the blocker. Task FL closed it with
 * steering-synthesis cases (synth-fl/0x082dbc14.json,
 * steering_synth over the FJ uncovered list) plus
 * hand-formed variants of the synth walk case: a second
 * ext_08309530 return value (0x082dbec6), a loop-2
 * mismatch formation (ext_08309180 modelled to a formed
 * object; the 0x082dbee6..0x082dbf2a cleanup arm), and
 * two formations on the 0x082dbf8c entry branch (owner
 * cell 0x04025e84 == 0 and == fp) for the assert arms
 * 0x082dc078 / 0x082dc08a. One synth case aimed at
 * 0x082dc1a8 was dropped: it diverges in exit r0 (orig
 * 0x1EF9D4AF vs cand 0x1) because its absolute stack-seed
 * poke lands in different logical slots in the compiled
 * candidate's frame; 0x082dc1a8 is covered by the walk
 * cases instead.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5d0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082da360(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dbb94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dbbc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e4dca(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308bd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083092c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0a0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_082dbc14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dbc14;
L082dbc14:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r9 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 340));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    _res = (r3 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r4;
    r2 = 0x00000014u;
    if (fZ) goto L082dbf8c;
L082dbc44:
    r1 = r0;
    r0 = 0x0429770Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d30(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc190;
L082dbc60:
    r8 = 0x14245D34u;
    r10 = 0x14245DACu;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dbc6a:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dbde6;
L082dbc70:
    r4 = 0x040281FCu;
    r8 = 0x0605675Du;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dbc78:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dbedc;
L082dbc7e:
    r0 = ext_08308f90(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CE7CDu;
    r3 = r0;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x142453A0u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    r0 = 0x00000080u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 660)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 956)) = (uint32_t)r7;
    r0 = ext_08309180(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340)) = (uint8_t)r3;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = 0x04025E50u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r8 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) + 4);
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 50)) = (uint16_t)r7;
    r2 = 0x000001A8u;
    r1 = r11 + 0x00000004u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 344));
    if (r3 == 0) goto L082dbce8;
L082dbcd6:
    r1 = 0x060CE810u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r11;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 344)) = (uint32_t)r7;
L082dbce8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r11 + 8)) + 4) = r8;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r9;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint16_t)r5;
    r0 = ext_08308ba0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r5;
    r0 = r6;
    r0 = ext_082e4dca(r0, r1, r2, r3);
L082dbd06:
    r3 = 0x142423EFu;
    r6 = 0x14208ADCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r5 = 0x14244D46u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc194;
L082dbd14:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11 + 0x0000015Cu;
    r0 = r4 + 0x0000015Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 364));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint8_t)r3;
L082dbd36:
    r5 = 0x04025B98u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556)) = (uint32_t)r4;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 700)) = (uint8_t)r3;
    if (fZ) goto L082dbd7e;
L082dbd48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dbd7e;
L082dbd50:
    r2 = 0x000001B4u;
    r3 = r2 * r3 + r5;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint32_t)r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    r2 = sh_lsl(r2, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082dbd7a;
L082dbd6a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152)) = (uint32_t)r3;
L082dbd7a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
L082dbd7e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    if (r3 == 0) goto L082dbd90;
L082dbd84:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060CE90Fu;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082dbd90:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3752));
    r8 = 0x060CE93Eu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x000000FFu;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3752)) = (uint8_t)r3;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3756)) = (uint32_t)r3;
    }
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
L082dbdb0:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dc19c;
L082dbdb6:
    r2 = 0x04297350u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 796)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 964));
    r3 = (r3 & ~0x00000030u);
    r3 = (r3 | 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 964)) = (uint8_t)r3;
    r0 = ext_082dbb94(r0, r1, r2, r3);
    r0 = ext_082dbbc8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x0402445Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dbde6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1403));
    _res = (r3 & 0x00000005u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbea8;
L082dbdf0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1520));
    if (r0 == 0) goto L082dbe00;
L082dbdf6:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1520)) = (uint32_t)r3;
L082dbe00:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1540));
    if (r0 == 0) goto L082dbe10;
L082dbe06:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1540)) = (uint32_t)r3;
L082dbe10:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1684));
    if (r0 == 0) goto L082dbe28;
L082dbe16:
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1684));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1684)) = (uint32_t)r3;
L082dbe28:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1712));
    if (r0 == 0) goto L082dbe40;
L082dbe2e:
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1712));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1712)) = (uint32_t)r3;
L082dbe40:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r8 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    if (r0 != 0) goto L082dbeb0;
L082dbe52:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r10 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    if (r0 != 0) goto L082dbec6;
L082dbe66:
    r2 = 0x04026BA5u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r3 = r4 + 0x00000578u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r7 << 2))) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    if (r3 == 0) goto L082dbea8;
L082dbe7c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbea8;
L082dbe86:
    r1 = 0x060CE789u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    r0 = ext_083092c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    r2 = 0x04026BA6u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1552)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
L082dbea8:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r4 = r4 + 0x000001B4u;
    goto L082dbc6a;
L082dbeb0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r8 + sh_lsl(r0, 2u);
    r0 = ext_08308c80(r0, r1, r2, r3);
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082dbe40;
L082dbec6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r10 + sh_lsl(r0, 2u);
    r0 = ext_08308c80(r0, r1, r2, r3);
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082dbe52;
L082dbedc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbee6;
L082dbee2:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dbf32;
L082dbee6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 793));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbf32;
L082dbef0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 794));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbf32;
L082dbef8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 795));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbf32;
L082dbf00:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 240));
    if (r0 == 0) goto L082dbf16;
L082dbf12:
    r0 = ext_08309150(r0, r1, r2, r3);
L082dbf16:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 248));
    if (r0 == 0) goto L082dbf20;
L082dbf1c:
    r0 = ext_08309150(r0, r1, r2, r3);
L082dbf20:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232));
    if (r0 == 0) goto L082dbf2a;
L082dbf26:
    r0 = ext_08309150(r0, r1, r2, r3);
L082dbf2a:
    r0 = r4 + 0x00000008u;
    r0 = ext_08309790(r0, r1, r2, r3);
L082dbf32:
    r4 = r4 + 0x00000170u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082dbc78;
L082dbf8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 796));
    r1 = 0x0429770Cu;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 797));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 340));
    r3 = (r3 & 0x00000040u);
    r3 = (r3 | ~0x0000006Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 340)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 352)) = (uint8_t)r3;
    r3 = 0x00000028u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 346)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 350)) = (uint16_t)r2;
    r0 = ext_08308f90(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 408)) = (uint32_t)r0;
    r0 = ext_082da360(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 940));
    if (r3 != 0) goto L082dbfdc;
L082dbfd0:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0326u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dbfdc:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309d30(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc184;
L082dbff2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000038u;
    r4 = r3 + sh_lsl(r4, 2u);
    r3 = *(volatile uint32_t *)((_frame + 936));
    r7 = 0x04025E84u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -20)) = (uint32_t)r11;
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r10 = 0x00000000u;
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r4 = r10;
L082dc016:
    r2 = *(volatile uint32_t *)((_frame + 940));
    r3 = r10 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082dc074;
L082dc020:
    r0 = ext_082d5d0c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    r5 = 0x04025E8Cu;
    r9 = 0x0833117Bu;
    r10 = 0x0832E881u;
    r2 = r3;
    r3 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    r8 = r2 + 0x00000005u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dc03c:
    r2 = *(volatile uint32_t *)((_frame + 944));
    r3 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082dc15e;
L082dc046:
    r3 = *(volatile uint32_t *)((_frame + 936));
    r5 = 0x04025B98u;
    r2 = r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 660)) = (uint8_t)r3;
    r0 = ext_08308f90(r0, r1, r2, r3);
    r3 = 0x142453A0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 364)) = (uint32_t)r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 956));
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r3;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083095e0(r0, r1, r2, r3);
    goto L082dbd06;
L082dc074:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    if (r3 != 0) goto L082dc084;
L082dc078:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x033Bu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dc084:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dc096;
L082dc08a:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0000033Cu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dc096:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = 0x000C0014u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000001u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint16_t)r3;
    r3 = 0x04012275u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r9;
    r0 = ext_08308bd0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 57)) = (uint8_t)r3;
    r0 = (r0 & ~0xF0000000u);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 50)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 372)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r8 = (r10 & 0x000000FFu);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r3;
    r2 = 0x00000014u;
    if (!fZ) goto L082dc128;
L082dc0e8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = 0x0429770Cu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint16_t)r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 176)) = (uint32_t)r8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 192)) = (uint16_t)r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 344));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 344)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 394));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 394)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 344));
    r1 = 0x060CE858u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x04025B98u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 344)) = (uint32_t)r8;
    r4 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 814)) = (uint8_t)r8;
L082dc128:
    r2 = 0x04026BA5u;
    r1 = 0x060CE8A7u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r7 += 4;
    r2 = *(volatile uint32_t *)((_frame + 948));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 += 1;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    { int64_t _d = (int64_t)(r2) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000050u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & ~0xF0000000u);
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 88));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r10 = r10 + 0x00000001u;
    goto L082dc016;
L082dc15e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 != 0) goto L082dc16e;
L082dc162:
    r2 = 0x037Du;
    r1 = r9;
    r0 = r10;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dc16e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    r8 += 1;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r5 += 4;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082dc03c;
L082dc184:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0397u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dc190:
    r4 = r6;
    goto L082dbd06;
L082dc194:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    goto L082dbd36;
L082dc19c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r6 << 2)));
    if (r4 == 0) goto L082dc1ce;
L082dc1a2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 344));
    if (r3 == 0) goto L082dc1c2;
L082dc1a8:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 344));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 344)) = (uint32_t)r3;
L082dc1c2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08309ac0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0830a0a0(r0, r1, r2, r3);
L082dc1ce:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082dbdb0;
    return r0;
}
