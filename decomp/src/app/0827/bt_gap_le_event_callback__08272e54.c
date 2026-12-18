/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96
 * compared zero failures, bespoke 114 compared (53 HAND cases in
 * verify_ej.py _cases_08272e54 plus the merged CQ/synth corpus)
 * zero failures; block coverage 159/159.
 * The function is a message-id dispatcher (entry r1 = id, r3 =
 * payload, entry r0 == 0): the compare tree selects the
 * 0x0c010b3e / 0x0c01023e entry-list arm, the 0x0c01013e /
 * 0x0c010a3e arm with its 0x082828f4 record build, the
 * 0x0c010d3e entry loop gated on [0x14241518 + 349], the
 * 0x0c01053e and 0x0c010005 lookup arms, the 0x0c010008 arm,
 * 0x0c00201b, and a set of single-send arms. Lookup helpers
 * (0x08281984, 0x08275274, 0x082828f4) are modelled to formed
 * scratch records; 0x08272104 is modelled to 0 inside the entry
 * loops and to the 0x03fffff2 magic where an arm branches on it;
 * 0x0826bfb0 is modelled to 0 because its pass-through would
 * leak the frame address into the result. The record-build gate
 * byte [_frame + 946] is written only by the stubbed 0x08283798
 * frame copy, so it is steered through the frame-poke model
 * (the record is registered in FP_RECORDS).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd6ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bbec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827161c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271a3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272034(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272dc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082756cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277d68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279140(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t bt_gap_le_event_callback(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272e54;
L08272e54:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r6 = r1;
    r5 = r3;
    r0 = 0x0830F803u;
    r3 = r1;
    r1 = 0x06049BB1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 == 0) goto L08272e94;
L08272e6e:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D6BC5u;
    r3 = 0x0743u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
L08272e8e:
    r0 = ext_08272104(r0, r1, r2, r3);
    goto L08273634;
L08272e94:
    if (r5 != 0) goto L08272ea6;
L08272e96:
    r2 = 0x060D6C23u;
    r3 = 0x074Au;
    r1 = r2 + 0x00000049u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08272ea6:
    r3 = 0x0C010B3Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272ef4;
L08272eac:
    if ((fC && !fZ)) goto L08272f6a;
L08272eae:
    r3 = r3 - 0x00000A4Fu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273774;
L08272eb8:
    if ((fC && !fZ)) goto L08272eda;
L08272eba:
    { int64_t _d = (int64_t)(r3) - (0x000000EAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000EAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082734a0;
L08272ec2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273676;
L08272eca:
    r3 = r3 - 0x0000DF00u;
    { int64_t _d = (int64_t)(r3) - (0x000000EDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000EDu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827364e;
L08272ed6:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273062;
L08272eda:
    r3 = 0x0C01053Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082735ba;
L08272ee2:
    if ((fC && !fZ)) goto L08272f16;
L08272ee4:
    r3 = r3 - 0x00000400u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272f1c;
L08272eec:
    r3 = r3 + 0x00000100u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272ed6;
L08272ef4:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08273050;
L08272f0a:
    r1 = 0x06049B2Bu;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08272ed6;
L08272f16:
    r3 = 0x0C010A3Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272ed6;
L08272f1c:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06049A48u;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0C01013Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000005u;
    if (!fZ) goto L0827313e;
L08272f36:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000000Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000026u;
L08272f48:
    r0 = ext_08283798(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x0000003Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000003Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082731a0;
L08272f52:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x14241518u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 350)) = (uint8_t)r4;
    r0 = ext_0827117c(r0, r1, r2, r3);
    r1 = 0x10000003u;
    r0 = 0x10000005u;
    r2 = r4;
    goto L08272e8e;
L08272f6a:
    r3 = 0x0C01103Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827377e;
L08272f72:
    if ((fC && !fZ)) goto L08273024;
L08272f74:
    r3 = r3 - 0x00000200u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827374a;
L08272f7e:
    r3 = r3 + 0x00000100u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827376a;
L08272f88:
    r3 = r3 - 0x00000200u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272ed6;
L08272f90:
    r3 = 0x14241518u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 349));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5 + 0x00000004u;
    if (!fZ) goto L08273106;
L08272fa2:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x06049AE1u;
    r9 = 0x0830F803u;
    r10 = 0x10000008u;
    r4 = r5;
L08272fbc:
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08273062;
L08272fc0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000013u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082730d6;
L08272fcc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08272fce:
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r3;
L08272fd2:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000011u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000011u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    *(volatile uint8_t *)((_frame + 959)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    { int64_t _d = (int64_t)(r3) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r2 = 0x0000001Fu;
    }
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r2;
    if (r3 == 0) goto L0827300c;
L08273000:
    r1 = r6 + 0x00000019u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000021u;
    r0 = ext_08283798(r0, r1, r2, r3);
L0827300c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r6 = r6 + r3;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08273062;
L08273020:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08272fbc;
L08273024:
    r3 = 0x0C01143Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273788;
L0827302c:
    r3 = r3 + 0x00000F00u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273792;
L08273036:
    r3 = r3 - 0x00001200u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    if (!fZ) goto L08272ed6;
L08273044:
    r3 = 0x14241518u;
    r0 = 0x1000002Au;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 349)) = (uint8_t)r2;
    r1 = r2;
    goto L08272e8e;
L08273050:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x0C01023Eu;
    r10 = 0x10000008u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r4 = r7;
L0827305e:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827306a;
L08273062:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827306a:
    r1 = r5;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000011u;
    r0 = ext_08283798(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r9)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082730c6;
L08273082:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x0000001Fu;
    }
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000009u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000009u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = r5;
    r2 = *(volatile uint8_t *)((_frame + 960));
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000021u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)((_frame + 960));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r1;
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r3;
L082730aa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    *(volatile uint8_t *)((_frame + 959)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273062;
L082730c2:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0827305e;
L082730c6:
    r1 = r5 + 0x00000008u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    r0 = ext_08283798(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082730aa;
L082730d6:
    { int64_t _d = (int64_t)(r2) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000015u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082730de;
L082730da:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272fce;
L082730de:
    { int64_t _d = (int64_t)(r2) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000012u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082730e6;
L082730e2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272fce;
L082730e6:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082730ee;
L082730ea:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272fce;
L082730ee:
    r2 = (r3 & 0x000000FEu);
    { int64_t _d = (int64_t)(r2) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082730fa;
L082730f6:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272fce;
L082730fa:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r9;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08272fd2;
L08273106:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273134;
L0827310a:
    r1 = 0x06049A9Bu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827310e:
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L08272ed6;
L08273116:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08272104(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    { uint64_t _s = (uint64_t)(r3) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = r6 + r3;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273062;
L0827312c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0827312e:
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08273116;
L08273132:
    goto L08273062;
L08273134:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x10000026u;
    r4 = r5;
    goto L0827312e;
L0827313e:
    r2 = 0x0000001Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    goto L08272f48;
L082731a0:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273424;
L082731a6:
    r1 = 0x0832C434u;
    r2 = 0x07CCu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082731f0;
L082731b6:
    r2 = r4;
    r1 = 0x060499F2u;
    r0 = 0x0830F803u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 944));
    *(volatile uint16_t *)((_frame + 932)) = (uint16_t)r3;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 934)) = (uint8_t)r3;
    r3 = 0x0406u;
    *(volatile uint16_t *)((_frame + 936)) = (uint16_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 938)) = (uint8_t)r3;
    r2 = r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000004u;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 939)) = (uint32_t)r3;
    r4 = 0x03FFFFF1u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    goto L08273062;
L082731f0:
    r3 = *(volatile uint8_t *)((_frame + 946));
    r4 = 0x14241518u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827332e;
L082731fc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
L08273200:
    r1 = 0x1424152Cu;
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r0;
    }
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Eu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 944));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 946));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint8_t)r3;
    r2 = 0x00000017u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 61)) = (uint8_t)r2;
    r7 = r5 + 0x00000022u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 62)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 63)) = (uint8_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000013u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r6 = r5 + 0x0000001Bu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Du;
    r0 = r6;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 34));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint8_t)r3;
    }
    if ((fC && !fZ)) {
        r2 = 0x00000006u;
    }
    if ((fC && !fZ)) {
        r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    }
    /* iteee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = r5 + 0x00000031u;
    }
    if ((!fC || fZ)) {
        r2 = 0x00000007u;
    }
    if ((!fC || fZ)) {
        r1 = r7;
    }
    if ((!fC || fZ)) {
        r0 = r5 + 0x00000030u;
    }
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827333a;
L0827328e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0832C471u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Au;
    r0 = ext_08283808(r0, r1, r2, r3);
    r3 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000002Au;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273334;
L082732ac:
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Au;
L082732b0:
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0826bbec(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08272dc8(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 38));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 34));
    r1 = (r3 | sh_lsl(r1, 16u));
    r0 = ext_081fd6ec(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    if (r0 == 0) goto L082732da;
L082732d6:
    { uint64_t _s = (uint64_t)(r0) + (0x0000003Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000003Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L082732ea;
L082732da:
    r2 = 0x060D6C73u;
    r3 = 0x0808u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082732ea:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = 0x0830F803u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 131));
    r1 = 0x060499BEu;
    r3 = (r3 & 0x000000FBu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)((_frame + 946));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082733bc;
L08273308:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 348));
    if (r1 != 0) goto L08273344;
L0827330e:
    r0 = 0x1000000Au;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 350)) = (uint8_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_08272104(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L08273376;
L08273322:
    r0 = *(volatile uint16_t *)((_frame + 944));
    r4 = 0x03FFFFF2u;
    r0 = ext_08272070(r0, r1, r2, r3);
    goto L08273062;
L0827332e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    goto L08273200;
L08273334:
    r1 = r5 + 0x0000001Cu;
    goto L082732b0;
L0827333a:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r5 + 0x00000029u;
    goto L082732b0;
L08273344:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104));
    if (r3 == 0) goto L08273358;
L08273348:
    r2 = 0x060D6D13u;
    r3 = 0x0817u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08273358:
    r2 = 0x0832C434u;
    r3 = 0x0818u;
    r1 = 0x00000024u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273322;
L0827336c:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08273376:
    r0 = 0x0C01043Eu;
    r0 = ext_08282c98(r0, r1, r2, r3);
    if (r0 != 0) goto L0827339e;
L0827337e:
    r3 = 0x08272765u;
    r0 = 0x0C01043Eu;
    r2 = 0x36B0u;
    r1 = r5;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08273392:
    if (fZ) goto L08273322;
L08273394:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0C01043Eu;
    r0 = ext_08282d90(r0, r1, r2, r3);
    goto L082733a8;
L0827339e:
    r3 = 0x14241430u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    r3 = 0x14241434u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
L082733a8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06049975u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08277d68(r0, r1, r2, r3);
    goto L08273062;
L082733bc:
    if (r0 != 0) goto L0827340a;
L082733be:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104));
    if (r3 == 0) goto L082733d0;
L082733c2:
    r2 = 0x060D6D7Au;
    r3 = 0x0832u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082733d0:
    r3 = 0x0834u;
    r2 = 0x0832C434u;
    r6 = 0x03FFFFF2u;
    r1 = 0x00000024u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r0;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)((_frame + 944));
    r0 = ext_08272034(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273322;
L082733f6:
    r3 = 0x082728C5u;
    r0 = 0x0C01043Eu;
    r2 = 0x36B0u;
    r1 = r5;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273392;
L0827340a:
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1000003Au;
    r0 = ext_08272104(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06049975u;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827341c:
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08273062;
L08273424:
    r5 = 0x14241518u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    if (r1 == 0) goto L0827343e;
L0827342c:
    r3 = 0x085Au;
    r2 = 0x0832C434u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304)) = (uint32_t)r3;
L0827343e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
    r0 = 0x1000000Au;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r1 = r4;
    goto L08272e8e;
L082734a0:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06049924u;
    r0 = 0x0830F803u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r3 = r8;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08281984(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082735b0;
L082734c0:
    r7 = 0x14241518u;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271178(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 304));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273542;
L082734d4:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273542;
L082734da:
    r1 = 0x06049882u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 304));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9 + r2;
    r0 = r6 + 0x00000023u;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L08273558;
L082734fa:
    r0 = 0x0C01043Eu;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0827350e;
L08273504:
    r1 = 0x060498D6u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0827350e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 304));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)((_frame + 946)) = (uint8_t)r2;
    r2 = r9 + 0x00000003u;
    *(volatile uint32_t *)((_frame + 947)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r2 = 0x08272405u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 40)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = ext_0827161c(r0, r1, r2, r3);
    goto L08273062;
L08273542:
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273558;
L08273548:
    r7 = 0x14241430u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    if (r3 != 0) goto L08273578;
L0827354e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 104));
    if (r3 == 0) goto L08273558;
L08273552:
    r0 = 0x0C01043Eu;
    r0 = ext_08282b50(r0, r1, r2, r3);
L08273558:
    r0 = r6;
    r0 = ext_0827161c(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
    r0 = 0x1000000Du;
    { uint64_t _s = (uint64_t)(r5) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r4;
    r0 = ext_08272104(r0, r1, r2, r3);
L08273570:
    r1 = 0x06049838u;
    r3 = r8;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827341c;
L08273578:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x14241434u;
    if (fZ) goto L082735a6;
L08273580:
    r0 = 0x0C01043Eu;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = 0x08272765u;
    r0 = 0x0C01043Eu;
    r2 = 0x36B0u;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x0C01043Eu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10)) = (uint16_t)r3;
    r0 = ext_08282d90(r0, r1, r2, r3);
    goto L08273558;
L082735a6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10)) = (uint16_t)r3;
    goto L08273558;
L082735b0:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = r8;
    r0 = ext_08275d80(r0, r1, r2, r3);
    goto L08273570;
L082735ba:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x060497E2u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFFFu;
    r0 = ext_08281984(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 939)) = (uint32_t)r3;
    r4 = r0;
    if (r0 == 0) goto L08273638;
L082735de:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 131));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08273638;
L082735e8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082735fe;
L082735ee:
    r2 = 0x060D6DE1u;
    r3 = 0x08C5u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082735fe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r0 != 0) goto L08273610;
L08273602:
    r2 = 0x060D6E46u;
    r3 = 0x08C7u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08273610:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000012u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x201Au;
    *(volatile uint16_t *)((_frame + 936)) = (uint16_t)r3;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08273626:
    r2 = 0x08272E55u;
    *(volatile uint8_t *)((_frame + 938)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000008u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
L08273634:
    r4 = r0;
    goto L08273062;
L08273638:
    r1 = 0x060497A8u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x201Bu;
    *(volatile uint16_t *)((_frame + 936)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273626;
L0827364e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r2 = 0x1001u;
    r0 = (r3 | sh_lsl(r0, 8u));
    *(volatile uint32_t *)((_frame + 945)) = (uint32_t)r4;
    *(volatile uint8_t *)((_frame + 949)) = (uint8_t)r4;
    *(volatile uint16_t *)((_frame + 946)) = (uint16_t)r2;
    r0 = ext_08271a3c(r0, r1, r2, r3);
    goto L08273062;
L08273676:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFFFu;
    r0 = ext_08281984(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273724;
L0827368a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r7 = 0x100FEE00u;
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    r0 = (r0 | r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282c98(r0, r1, r2, r3);
    if (r0 == 0) goto L082736a6;
L0827369e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = (r0 | r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282b50(r0, r1, r2, r3);
L082736a6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109)) = (uint8_t)r3;
    if (r4 == 0) goto L0827371c;
L082736b4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L082736f4;
L082736b8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082736ee;
L082736c0:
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
L082736cc:
    r3 = r3 - 0x00008000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827a8a0(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827a830(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082736e4:
    r0 = r4;
    r0 = ext_082756cc(r0, r1, r2, r3);
    goto L08272ed6;
L082736ee:
    r3 = 0x00003000u;
    goto L082736cc;
L082736f4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r3 = r1 - 0x00000023u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827370a;
L082736fe:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    r0 = ext_08275c34(r0, r1, r2, r3);
    goto L08272ed6;
L0827370a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 >> 0) & 0x00000FFFu;
    r3 = ~sh_lsl(r3, 17u);
    r3 = ~sh_lsr(r3, 17u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    goto L082736e4;
L0827371c:
    r1 = 0x0604671Du;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827310e;
L08273724:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L08273746;
L08273728:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x0604975Cu;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827373e:
    r0 = 0x10000016u;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    goto L08272e8e;
L08273746:
    r1 = 0x03FFFFF1u;
    goto L0827373e;
L0827374a:
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x10000027u;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r1 = r4;
    goto L08272e8e;
L0827376a:
    r0 = 0x10000028u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272e8e;
L08273774:
    { uint64_t _s = (uint64_t)(r5) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08279140(r0, r1, r2, r3);
    goto L08272ed6;
L0827377e:
    r0 = 0x10000029u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272e8e;
L08273788:
    r0 = 0x1000002Du;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272e8e;
L08273792:
    r0 = 0x1000003Cu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272e8e;
    return r0;
}
