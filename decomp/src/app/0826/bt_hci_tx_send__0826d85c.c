/*
 * bt_hci_tx_send -- S865 stock function at 0x0826d85c.
 *
 * C conversion (Task FD, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FD run,
 * 2026-12-18): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke 25 compared, zero failures; block coverage 76/76.
 * The function is a state-machine walk over a circular
 * cell list rooted at the global object [[0x142416fc] +
 * 0x24]: each cell's first word links the next cell,
 * [cell+4] is the node (0 = empty), and the walk ends
 * when the cursor wraps to the start cell with no node
 * seen in the last pass. FC's synth corpus formed only
 * the empty walk (26/76); Task FD formed the full state
 * (HAND builder _cases_0826d85c in verify_ej.py): the
 * globals are steered by pokes (root pointer 0x142416fc,
 * flag bytes 0x14241400 / 0x14241405, sl-source halfwords
 * at 0x14241520 / 0x14241524, the table halfword at
 * [0x14241518 + 4], the cursor-compare pointer
 * 0x14241898); ext_0826b9e4 returns sb, a pointer to a
 * halfword counter the walk decrements; ext_08281eba is
 * modelled with a word write at [r0] clearing the cell's
 * node slot (the unlink its call site implies -- without
 * it the walk reprocesses the node forever); the node
 * callback at [node+8] is formed at the declared
 * indirect-call target 0x0f000001 under the FB model
 * (vdz.INDIRECT_CALL, mechanism-checked arrival, this
 * record only); block 0x0826d8be is the log for
 * node+0x13 wrapping to 0, formed with node pointer
 * 0xffffffed.
 * Callees are external symbols (ext_*), resolved by the
 * link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b9e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bbb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826d7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826d7e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972d2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972ec(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t bt_hci_tx_send(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0826d85c;
L0826d85c:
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
    r0 = ext_08297288(r0, r1, r2, r3);
    if (r0 == 0) goto L0826d878;
L0826d86c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826d86e:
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
L0826d878:
    r3 = 0x142416FCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36));
    r8 = r3;
    if (r2 != 0) goto L0826d890;
L0826d882:
    r2 = 0x060D48D4u;
    r3 = 0x02D1u;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d890:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r11 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r6 = r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826d8a0:
    r3 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = 0x00000000u;
    }
L0826d8a8:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826dbe8;
L0826d8b0:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000013u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000013u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    s16 = r3;
    if (!fZ) goto L0826d8d0;
L0826d8be:
    r2 = 0x060D493Bu;
    r0 = s16;
    r3 = 0x02E9u;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d8d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0826d8e8;
L0826d8d8:
    r2 = 0x060D49B0u;
    r3 = 0x02EAu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d8e8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d95a;
L0826d8ee:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_0826bbb4(r0, r1, r2, r3);
    r7 = r0;
    r0 = ext_0826b9e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    if (fZ) goto L0826d924;
L0826d90a:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d91e;
L0826d90e:
    r2 = 0x060D4A3Bu;
    r3 = 0x017Du;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d91e:
    r3 = 0x14241400u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0826d956;
L0826d924:
    r3 = 0x14241520u;
L0826d926:
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
L0826d92a:
    r0 = ext_082972d8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = ext_082972d2(r0, r1, r2, r3);
    r7 = r0;
    r0 = ext_082972dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 964));
    r1 = 0x06042CE4u;
    *(volatile uint32_t *)((_frame + 944)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241405u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0826d962;
L0826d950:
    r0 = ext_08283370(r0, r1, r2, r3);
    goto L0826d86c;
L0826d956:
    r3 = 0x14241524u;
    goto L0826d926;
L0826d95a:
    r10 = 0x00000000u;
    r9 = r10;
    goto L0826d92a;
L0826d962:
    r0 = ext_082972d8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826d982;
L0826d968:
    r0 = ext_082972d2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d86c;
L0826d972:
    r0 = ext_082972dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d86c;
L0826d97c:
    r0 = ext_0826d7c0(r0, r1, r2, r3);
    goto L0826d86c;
L0826d982:
    r0 = ext_082972d2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d86c;
L0826d98e:
    r0 = ext_0826d7e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    r0 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826daba;
L0826d99c:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826daee;
L0826d9a6:
    r3 = 0x14241898u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d9bc;
L0826d9ae:
    r2 = 0x060D4AA9u;
    r3 = 0x0309u;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d9bc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    if (r0 == 0) goto L0826da1a;
L0826d9ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    if (r3 == 0) goto L0826da1a;
L0826d9d4:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826da1a;
L0826d9d8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826da9c;
L0826d9e0:
    r2 = 0x02080401u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r2;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000018u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint16_t)r3;
    r0 = ext_082972ec(r0, r1, r2, r3);
    if (r0 == 0) goto L0826da1a;
L0826da0a:
    r2 = 0x060D4B15u;
    r3 = 0x0319u;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826da1a:
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    { int64_t _d = (int64_t)(r5) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r10)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0826dab6;
L0826da20:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = 0x06042C92u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r0 = 0x0830F7B1u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -8));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r5 = r5 - r10;
    r7 = r5 & 0xFFFFu;
    r5 = r10;
L0826da3c:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
L0826da50:
    if (r5 == 0) goto L0826da6e;
L0826da52:
    r0 = s16;
    r1 = r5;
    r0 = ext_082972ec(r0, r1, r2, r3);
    if (r0 == 0) goto L0826da6e;
L0826da5e:
    r2 = 0x060D4BF4u;
    r3 = 0x034Eu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826da6e:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826dba0;
L0826da74:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000030u) | ((r2 << 4) & 0x00000030u);
    r0 = r4 + 0x00000018u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r3;
    r2 = r7;
    r1 = r0 + r10;
    r0 = ext_08283810(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r7;
L0826da8e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r5 = *(volatile uint32_t *)((_frame + 960));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r6;
    goto L0826daa6;
L0826da9c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r6;
L0826daa6:
    r3 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d8a8;
L0826daae:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d8a0;
L0826dab4:
    goto L0826d86c;
L0826dab6:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826da3c;
L0826daba:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826daea;
L0826dabe:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    if (r2 == 0) goto L0826db18;
L0826dac4:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + 0x00000004u;
    if (fZ) goto L0826dadc;
L0826dace:
    r2 = 0x060D4B8Bu;
    r3 = 0x00000338u;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826dadc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint16_t)r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826da50;
L0826daea:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826db18;
L0826daee:
    r2 = 0x14241898u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    if (r2 == 0) goto L0826db18;
L0826daf6:
    r2 = 0x14241518u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    if (r2 == 0) goto L0826db18;
L0826dafc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = 0x06042C4Au;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r0 = 0x0830F7B1u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_08283370(r0, r1, r2, r3);
L0826db14:
    r0 = 0x0C000001u;
    goto L0826d86e;
L0826db18:
    r1 = 0x06042C09u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826db38;
L0826db28:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826db14;
L0826db30:
    r3 = 0x14241518u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint16_t)r2;
    goto L0826db14;
L0826db38:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826db14;
L0826db3c:
    r2 = 0x14241518u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826db14;
L0826db44:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint16_t)r3;
    goto L0826db14;
L0826dba0:
    r1 = r7;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281eba(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826dbe2;
L0826dbae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r3 == 0) goto L0826dbdc;
L0826dbb2:
    r1 = 0x06042BC1u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = r7;
    r0 = r4;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826da8e;
L0826dbcc:
    r3 = 0x0361u;
L0826dbd0:
    r2 = 0x0832BD16u;
    r1 = r4;
    r0 = r7;
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0826da8e;
L0826dbdc:
    r3 = 0x00000364u;
    goto L0826dbd0;
L0826dbe2:
    r3 = 0x00000368u;
    goto L0826dbd0;
L0826dbe8:
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r5;
    goto L0826da8e;
    return r0;
}
