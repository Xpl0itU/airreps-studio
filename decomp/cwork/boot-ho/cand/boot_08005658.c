/*
 * boot_08005658 — boot region, flash 0x08005658, entry of shared-body
 * unit span [0x08005658, 0x08005780).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005658  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0800565c  ldr r5, [pc, #0x11c]
 *   0x0800565e  ldr.w r3, [r5, #0xe4]
 *   0x08005662  bic sb, r0, #0x8000000
 *   0x08005666  cmp sb, r3
 *   0x08005668  sub sp, #0x14
 *   0x0800566a  bhi.w #0x8005774
 *   0x0800566e  cbnz r1, #0x80056a2
 *   0x08005670  ubfx r3, r0, #0, #0xc
 *   0x08005674  cmp r3, #0
 *   0x08005676  ite eq
 *   0x08005678  movs r4, #0
 *   0x0800567a  mvn r4, #2
 *   0x0800567e  mov.w r7, #0x1000
 *   0x08005682  mov.w r8, #1
 *   0x08005686  movs r3, #0
 *   0x08005688  add.w r2, sp, #7
 *   0x0800568c  mov r1, r7
 *   0x0800568e  orr r0, r0, #0x8000000
 *   0x08005692  strb.w r3, [sp, #7]
 *   0x08005696  bl #0x8004ce0
 *   0x0800569a  ldrb.w r6, [sp, #7]
 *   0x0800569e  cbz r6, #0x80056e2
 *   0x080056a0  b #0x80056a0
 *   0x080056a2  cmp r1, #1
 *   0x080056a4  bne #0x80056be
 *   0x080056a6  ubfx r3, r0, #0, #0xf
 *   0x080056aa  cmp r3, #0
 *   0x080056ac  ite eq
 *   0x080056ae  movs r4, #0
 *   0x080056b0  mvn r4, #2
 *   0x080056b4  mov.w r7, #0x8000
 *   0x080056b8  mov.w r8, #2
 *   0x080056bc  b #0x8005686
 *   0x080056be  cmp r1, #2
 *   0x080056c0  bne #0x80056d8
 *   0x080056c2  uxth r3, r0
 *   0x080056c4  cmp r3, #0
 *   0x080056c6  ite eq
 *   0x080056c8  movs r4, #0
 *   0x080056ca  mvn r4, #2
 *   0x080056ce  mov.w r7, #0x10000
 *   0x080056d2  mov.w r8, #4
 *   0x080056d6  b #0x8005686
 *   0x080056d8  movs r7, #0
 *   0x080056da  mvn r4, #2
 *   0x080056de  mov r8, r7
 *   0x080056e0  b #0x8005686
 *   0x080056e2  mov r1, sb
 *   0x080056e4  ldr.w r0, [r5, #0xec]
 *   0x080056e8  bl #0x800a4b4
 *   0x080056ec  adds r3, r0, #1
 *   0x080056ee  it eq
 *   0x080056f0  mvn r4, #2
 *   0x080056f4  orr sb, sb, #0x8000000
 *   0x080056f8  mov r3, r6
 *   0x080056fa  cmp r7, r3
 *   0x080056fc  bhi #0x8005708
 *   0x080056fe  movs r4, #0
 *   0x08005700  mov r0, r4
 *   0x08005702  add sp, #0x14
 *   0x08005704  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08005708  ldr.w r2, [sb, r3]
 *   0x0800570c  adds r2, #1
 *   0x0800570e  bne #0x8005714
 *   0x08005710  adds r3, #4
 *   0x08005712  b #0x80056fa
 *   0x08005714  cmp r4, #0
 *   0x08005716  bne #0x8005700
 *   0x08005718  orr.w r8, r0, r8, lsl #28
 *   0x0800571c  add r1, sp, #0xc
 *   0x0800571e  movs r0, #1
 *   0x08005720  bl #0x800c0e0
 *   0x08005724  ldrb.w r3, [r5, #0x164]
 *   0x08005728  bic r6, r8, #0xf0000000
 *   0x0800572c  cbz r3, #0x800573a
 *   0x0800572e  ldr.w r3, [r5, #0xf0]
 *   0x08005732  cmp r6, r3
 *   0x08005734  blo #0x8005754
 *   0x08005736  movs r0, #2
 *   0x08005738  b #0x800574a
 *   0x0800573a  bl #0x8003174
 *   0x0800573e  ldrb.w r3, [r5, #0x164]
 *   0x08005742  cmp r3, #0
 *   0x08005744  bne #0x800572e
 *   0x08005746  mvn r0, #0xe
 *   0x0800574a  add sp, #0x14
 *   0x0800574c  pop.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x08005750  b.w #0x8003f98
 *   0x08005754  ldr.w r3, [r5, #0xe8]
 *   0x08005758  ldr.w r0, [r5, #0xec]
 *   0x0800575c  ldr r3, [r3, #0xc]
 *   0x0800575e  mov r1, r8
 *   0x08005760  blx r3
 *   0x08005762  mov r4, r0
 *   0x08005764  cbnz r0, #0x8005770
 *   0x08005766  add r1, sp, #8
 *   0x08005768  movs r0, #1
 *   0x0800576a  bl #0x800c0e0
 *   0x0800576e  b #0x8005700
 *   0x08005770  movs r0, #6
 *   0x08005772  b #0x800574a
 *   0x08005774  mvn r4, #2
 *   0x08005778  b #0x8005700
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004ce0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a4b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08005658"), used))
uint32_t boot_08005658(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005658;
L08005658:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04015000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 228));
    r9 = (r0 & ~0x08000000u);
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005774;
L0800566e:
    if (r1 != 0) goto L080056a2;
L08005670:
    r3 = (r0 >> 0) & 0x00000FFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
    if (!fZ) {
        r4 = ~0x00000002u;
    }
    r7 = 0x00001000u;
    r8 = 0x00000001u;
L08005686:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000007u;
    r1 = r7;
    r0 = (r0 | 0x08000000u);
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r3;
    r0 = ext_08004ce0(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)((_frame + 983));
    if (r6 == 0) goto L080056e2;
L080056a0:
    goto L080056a0;
L080056a2:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080056be;
L080056a6:
    r3 = (r0 >> 0) & 0x00007FFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
    if (!fZ) {
        r4 = ~0x00000002u;
    }
    r7 = 0x00008000u;
    r8 = 0x00000002u;
    goto L08005686;
L080056be:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080056d8;
L080056c2:
    r3 = r0 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
    if (!fZ) {
        r4 = ~0x00000002u;
    }
    r7 = 0x00010000u;
    r8 = 0x00000004u;
    goto L08005686;
L080056d8:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = ~0x00000002u;
    r8 = r7;
    goto L08005686;
L080056e2:
    r1 = r9;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 236));
    r0 = ext_0800a4b4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = ~0x00000002u;
    }
    r9 = (r9 | 0x08000000u);
    r3 = r6;
L080056fa:
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005708;
L080056fe:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005700:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005708:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + r3));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (!fZ) goto L08005714;
L08005710:
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L080056fa;
L08005714:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005700;
L08005718:
    r8 = (r0 | sh_lsl(r8, 28u));
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 356));
    r6 = (r8 & ~0xF0000000u);
    if (r3 == 0) goto L0800573a;
L0800572e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 240));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005754;
L08005736:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800574a;
L0800573a:
    r0 = ext_08003174(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 356));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800572e;
L08005746:
    r0 = ~0x0000000Eu;
L0800574a:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08005754:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 232));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 236));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = r8;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08005770;
L08005766:
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    goto L08005700;
L08005770:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800574a;
L08005774:
    r4 = ~0x00000002u;
    goto L08005700;
    return r0;
}
