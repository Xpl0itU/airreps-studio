/*
 * fn_0833efe4 — S865 CM4 image, flash 0x0833EFE4, 146 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0833efe4  push {r3, r4, r5, r6, r7, lr}
 *   0x0833efe6  ldr r3, [pc, #0x90]
 *   0x0833efe8  ldr r3, [r3]
 *   0x0833efea  tst r0, r3
 *   0x0833efec  mov r5, lr
 *   0x0833efee  mov r4, r0
 *   0x0833eff0  bne #0x833f072
 *   0x0833eff2  cmp r0, #0
 *   0x0833eff4  beq #0x833f072
 *   0x0833eff6  lsls r3, r0, #0x1d
 *   0x0833eff8  itt ne
 *   0x0833effa  bic r4, r0, #7
 *   0x0833effe  adds r4, #8
 *   0x0833f000  add.w r0, r4, #0x30
 *   0x0833f004  bl #0x833fc50
 *   0x0833f008  cbz r0, #0x833f072
 *   0x0833f00a  add.w r7, r0, #0x1f
 *   0x0833f00e  str r5, [r0, #-0x8]
 *   0x0833f012  bic r7, r7, #0x1f
 *   0x0833f016  add.w r5, r0, #0x18
 *   0x0833f01a  cmp r7, r5
 *   0x0833f01c  bls #0x833f02c
 *   0x0833f01e  ldr r1, [pc, #0x5c]
 *   0x0833f020  movw r2, #0x321
 *   0x0833f024  add.w r0, r1, #0x4c
 *   0x0833f028  bl #0x83401c0
 *   0x0833f02c  add.w r6, r4, #0x1f
 *   0x0833f030  add r6, r5
 *   0x0833f032  subs r6, r6, r7
 *   0x0833f034  bic r6, r6, #0x1f
 *   0x0833f038  adds r4, #0x18
 *   0x0833f03a  adds r3, r7, r6
 *   0x0833f03c  add r4, r5
 *   0x0833f03e  cmp r3, r4
 *   0x0833f040  bls #0x833f050
 *   0x0833f042  ldr r1, [pc, #0x3c]
 *   0x0833f044  mov.w r2, #0x324
 *   0x0833f048  add.w r0, r1, #0x4c
 *   0x0833f04c  bl #0x83401c0
 *   0x0833f050  mov r1, r6
 *   0x0833f052  mov r0, r7
 *   0x0833f054  bl #0x83400e0
 *   0x0833f058  cbz r0, #0x833f068
 *   0x0833f05a  ldr r1, [pc, #0x28]
 *   0x0833f05c  movw r2, #0x329
 *   0x0833f060  add.w r0, r1, #0x4c
 *   0x0833f064  bl #0x83401c0
 *   0x0833f068  mov r0, r5
 *   0x0833f06a  pop.w {r3, r4, r5, r6, r7, lr}
 *   0x0833f06e  b.w #0x833ff40
 *   0x0833f072  movs r0, #0
 *   0x0833f074  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fc50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083400e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0833efe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0833efe4;
L0833efe4:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1422F5FCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    _res = (r0 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = lr_;
    r4 = r0;
    if (!fZ) goto L0833f072;
L0833eff2:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833f072;
L0833eff6:
    r3 = sh_lsl(r0, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = (r0 & ~0x00000007u);
    }
    if (!fZ) {
        r4 = r4 + 0x00000008u;
    }
    r0 = r4 + 0x00000030u;
    r0 = ext_0833fc50(r0, r1, r2, r3);
    if (r0 == 0) goto L0833f072;
L0833f00a:
    r7 = r0 + 0x0000001Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8)) = (uint32_t)r5;
    r7 = (r7 & ~0x0000001Fu);
    r5 = r0 + 0x00000018u;
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0833f02c;
L0833f01e:
    r1 = 0x06017901u;
    r2 = 0x0321u;
    r0 = r1 + 0x0000004Cu;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833f02c:
    r6 = r4 + 0x0000001Fu;
    r6 = r6 + r5;
    { int64_t _d = (int64_t)(r6) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r7)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (r6 & ~0x0000001Fu);
    { uint64_t _s = (uint64_t)(r4) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r7) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = r4 + r5;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0833f050;
L0833f042:
    r1 = 0x0601796Au;
    r2 = 0x00000324u;
    r0 = r1 + 0x0000004Cu;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833f050:
    r1 = r6;
    r0 = r7;
    r0 = ext_083400e0(r0, r1, r2, r3);
    if (r0 == 0) goto L0833f068;
L0833f05a:
    r1 = 0x06017A0Bu;
    r2 = 0x0329u;
    r0 = r1 + 0x0000004Cu;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833f068:
    r0 = r5;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0833f072:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
