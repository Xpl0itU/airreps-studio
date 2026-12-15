/*
 * func_08305498 — S865 CM4 image, flash 0x08305498, 520 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08305498  push {r3, r4, r5, lr}
 *   0x0830549a  ldr r3, [pc, #0x1c]
 *   0x0830549c  ldr r5, [r3]
 *   0x0830549e  ldr r3, [r5, #0x3c]
 *   0x083054a0  mov r4, r0
 *   0x083054a2  cbnz r3, #0x83054ac
 *   0x083054a4  movs r0, #0x24
 *   0x083054a6  bl #0x83096b0
 *   0x083054aa  str r0, [r5, #0x3c]
 *   0x083054ac  ldr r1, [r5, #0x3c]
 *   0x083054ae  mov r0, r4
 *   0x083054b0  pop.w {r3, r4, r5, lr}
 *   0x083054b4  b.w #0x83054bc
 *   0x083054bc  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x083054c0  mov r7, r0
 *   0x083054c2  str r1, [sp, #4]
 *   0x083054c4  bl #0x83079d8
 *   0x083054c8  ldr r1, [sp, #4]
 *   0x083054ca  mov r8, r0
 *   0x083054cc  mov r0, r7
 *   0x083054ce  bl #0x83079e0
 *   0x083054d2  ldr r3, [r0, #0x14]
 *   0x083054d4  lsls r2, r3, #0x1e
 *   0x083054d6  mov r4, r0
 *   0x083054d8  addw r6, r3, #0x76c
 *   0x083054dc  bne #0x83054ea
 *   0x083054de  movs r2, #0x64
 *   0x083054e0  sdiv r3, r6, r2
 *   0x083054e4  mls r3, r2, r3, r6
 *   0x083054e8  cbnz r3, #0x830554a
 *   0x083054ea  mov.w r3, #0x190
 *   0x083054ee  sdiv r5, r6, r3
 *   0x083054f2  mls r5, r3, r5, r6
 *   0x083054f6  clz r5, r5
 *   0x083054fa  lsrs r5, r5, #5
 *   0x083054fc  ldr r3, [pc, #0x1a0]
 *   0x083054fe  movs r2, #0x30
 *   0x08305500  mla r5, r2, r5, r3
 *   0x08305504  bl #0x83068ec
 *   0x08305508  bl #0x8306904
 *   0x0830550c  ldr r3, [pc, #0x194]
 *   0x0830550e  ldr r3, [r3]
 *   0x08305510  cbz r3, #0x8305568
 *   0x08305512  ldr.w r3, [r8, #4]
 *   0x08305516  cmp r3, r6
 *   0x08305518  bne #0x830554e
 *   0x0830551a  ldr.w r1, [r8]
 *   0x0830551e  ldrd r6, r7, [r7]
 *   0x08305522  ldrd r2, r3, [r8, #0x20]
 *   0x08305526  cbnz r1, #0x830555e
 *   0x08305528  cmp r6, r2
 *   0x0830552a  sbcs.w r3, r7, r3
 *   0x0830552e  bge #0x8305578
 *   0x08305530  ldrd r2, r3, [r8, #0x48]
 *   0x08305534  cmp r6, r2
 *   0x08305536  sbcs.w r3, r7, r3
 *   0x0830553a  ite lt
 *   0x0830553c  movs r3, #1
 *   0x0830553e  movs r3, #0
 *   0x08305540  str r3, [r4, #0x20]
 *   0x08305542  blt #0x830557c
 *   0x08305544  ldr.w r1, [r8, #0x28]
 *   0x08305548  b #0x8305580
 *   0x0830554a  movs r5, #1
 *   0x0830554c  b #0x83054fc
 *   0x0830554e  mov r0, r6
 *   0x08305550  bl #0x830679c
 *   0x08305554  cmp r0, #0
 *   0x08305556  bne #0x830551a
 *   0x08305558  mov.w r3, #-1
 *   0x0830555c  b #0x8305568
 *   0x0830555e  cmp r6, r2
 *   0x08305560  sbcs.w r3, r7, r3
 *   0x08305564  bge #0x830556c
 *   0x08305566  movs r3, #0
 *   0x08305568  str r3, [r4, #0x20]
 *   0x0830556a  b #0x8305544
 *   0x0830556c  ldrd r2, r3, [r8, #0x48]
 *   0x08305570  cmp r6, r2
 *   0x08305572  sbcs.w r3, r7, r3
 *   0x08305576  bge #0x8305566
 *   0x08305578  movs r3, #1
 *   0x0830557a  str r3, [r4, #0x20]
 *   0x0830557c  ldr.w r1, [r8, #0x50]
 *   0x08305580  mov.w r3, #0xe10
 *   0x08305584  movs r0, #0x3c
 *   0x08305586  sdiv r6, r1, r3
 *   0x0830558a  mls r3, r3, r6, r1
 *   0x0830558e  ldr r1, [r4, #4]
 *   0x08305590  sdiv r2, r3, r0
 *   0x08305594  mls r0, r0, r2, r3
 *   0x08305598  ldr r3, [r4]
 *   0x0830559a  subs r1, r1, r2
 *   0x0830559c  ldr r2, [r4, #8]
 *   0x0830559e  str r1, [r4, #4]
 *   0x083055a0  subs r3, r3, r0
 *   0x083055a2  subs r2, r2, r6
 *   0x083055a4  cmp r3, #0x3b
 *   0x083055a6  str r3, [r4]
 *   0x083055a8  str r2, [r4, #8]
 *   0x083055aa  ble #0x8305618
 *   0x083055ac  adds r1, #1
 *   0x083055ae  str r1, [r4, #4]
 *   0x083055b0  subs r3, #0x3c
 *   0x083055b2  str r3, [r4]
 *   0x083055b4  ldr r3, [r4, #4]
 *   0x083055b6  cmp r3, #0x3b
 *   0x083055b8  ble #0x8305624
 *   0x083055ba  adds r2, #1
 *   0x083055bc  str r2, [r4, #8]
 *   0x083055be  subs r3, #0x3c
 *   0x083055c0  str r3, [r4, #4]
 *   0x083055c2  ldr r3, [r4, #8]
 *   0x083055c4  cmp r3, #0x17
 *   0x083055c6  ble #0x8305630
 *   0x083055c8  ldr r2, [r4, #0x1c]
 *   0x083055ca  adds r2, #1
 *   0x083055cc  str r2, [r4, #0x1c]
 *   0x083055ce  ldr r2, [r4, #0x18]
 *   0x083055d0  adds r2, #1
 *   0x083055d2  cmp r2, #6
 *   0x083055d4  it gt
 *   0x083055d6  movs r2, #0
 *   0x083055d8  str r2, [r4, #0x18]
 *   0x083055da  ldr r2, [r4, #0xc]
 *   0x083055dc  subs r3, #0x18
 *   0x083055de  adds r2, #1
 *   0x083055e0  str r3, [r4, #8]
 *   0x083055e2  ldr r3, [r4, #0x10]
 *   0x083055e4  str r2, [r4, #0xc]
 *   0x083055e6  ldr.w r1, [r5, r3, lsl #2]
 *   0x083055ea  cmp r2, r1
 *   0x083055ec  ble #0x830560c
 *   0x083055ee  cmp r3, #0xb
 *   0x083055f0  sub.w r2, r2, r1
 *   0x083055f4  str r2, [r4, #0xc]
 *   0x083055f6  add.w r2, r3, #1
 *   0x083055fa  itett eq
 *   0x083055fc  ldr r3, [r4, #0x14]
 *   0x083055fe  str r2, [r4, #0x10]
 *   0x08305600  movs r2, #0
 *   0x08305602  adds r3, #1
 *   0x08305604  ittt eq
 *   0x08305606  str r2, [r4, #0x10]
 *   0x08305608  str r3, [r4, #0x14]
 *   0x0830560a  str r2, [r4, #0x1c]
 *   0x0830560c  bl #0x83068f8
 *   0x08305610  mov r0, r4
 *   0x08305612  add sp, #8
 *   0x08305614  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08305618  cmp r3, #0
 *   0x0830561a  bge #0x83055b4
 *   0x0830561c  subs r1, #1
 *   0x0830561e  str r1, [r4, #4]
 *   0x08305620  adds r3, #0x3c
 *   0x08305622  b #0x83055b2
 *   0x08305624  cmp r3, #0
 *   0x08305626  bge #0x83055c2
 *   0x08305628  subs r2, #1
 *   0x0830562a  str r2, [r4, #8]
 *   0x0830562c  adds r3, #0x3c
 *   0x0830562e  b #0x83055c0
 *   0x08305630  cmp r3, #0
 *   0x08305632  bge #0x830560c
 *   0x08305634  ldr r2, [r4, #0x1c]
 *   0x08305636  subs r2, #1
 *   0x08305638  str r2, [r4, #0x1c]
 *   0x0830563a  ldr r2, [r4, #0x18]
 *   0x0830563c  subs r2, #1
 *   0x0830563e  it mi
 *   0x08305640  movs r2, #6
 *   0x08305642  str r2, [r4, #0x18]
 *   0x08305644  ldr r2, [r4, #0xc]
 *   0x08305646  adds r3, #0x18
 *   0x08305648  subs r2, #1
 *   0x0830564a  str r2, [r4, #0xc]
 *   0x0830564c  str r3, [r4, #8]
 *   0x0830564e  cmp r2, #0
 *   0x08305650  bne #0x830560c
 *   0x08305652  ldr r3, [r4, #0x10]
 *   0x08305654  subs r3, #1
 *   0x08305656  bmi #0x8305664
 *   0x08305658  str r3, [r4, #0x10]
 *   0x0830565a  ldr r3, [r4, #0x10]
 *   0x0830565c  ldr.w r3, [r5, r3, lsl #2]
 *   0x08305660  str r3, [r4, #0xc]
 *   0x08305662  b #0x830560c
 *   0x08305664  movs r3, #0xb
 *   0x08305666  str r3, [r4, #0x10]
 *   0x08305668  ldr r3, [r4, #0x14]
 *   0x0830566a  subs r2, r3, #1
 *   0x0830566c  str r2, [r4, #0x14]
 *   0x0830566e  addw r2, r3, #0x76b
 *   0x08305672  lsls r3, r2, #0x1e
 *   0x08305674  bne #0x8305682
 *   0x08305676  movs r1, #0x64
 *   0x08305678  sdiv r3, r2, r1
 *   0x0830567c  mls r3, r1, r3, r2
 *   0x08305680  cbnz r3, #0x830569c
 *   0x08305682  mov.w r1, #0x190
 *   0x08305686  sdiv r3, r2, r1
 *   0x0830568a  mls r3, r1, r3, r2
 *   0x0830568e  clz r3, r3
 *   0x08305692  lsrs r3, r3, #5
 *   0x08305694  add.w r3, r3, #0x16c
 *   0x08305698  str r3, [r4, #0x1c]
 *   0x0830569a  b #0x830565a
 *   0x0830569c  movs r3, #1
 *   0x0830569e  b #0x8305694
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830679c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083068ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083068f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306904(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08305498(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08305498;
L08305498:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14208D8Cu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    r4 = r0;
    if (r3 != 0) goto L083054ac;
L083054a4:
    r0 = 0x00000024u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083096b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r0;
L083054ac:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L083054bc;
L083054bc:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = ext_083079d8(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r8 = r0;
    r0 = r7;
    r0 = ext_083079e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    r6 = r3 + 0x0000076Cu;
    if (!fZ) goto L083054ea;
L083054de:
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r6 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r6 / (int32_t)r2);
    r3 = r6 - r2 * r3;
    if (r3 != 0) goto L0830554a;
L083054ea:
    r3 = 0x00000190u;
    r5 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r6 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r6 / (int32_t)r3);
    r5 = r6 - r3 * r5;
    r5 = r5 ? (uint32_t)__builtin_clz(r5) : 32u;
    r5 = sh_lsr(r5, 0x00000005u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L083054fc:
    r3 = 0x08338664u;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2 * r5 + r3;
    r0 = ext_083068ec(r0, r1, r2, r3);
    r0 = ext_08306904(r0, r1, r2, r3);
    r3 = 0x14247C2Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08305568;
L08305512:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830554e;
L0830551a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7)) + 4);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 32));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 32)) + 4);
    if (r1 != 0) goto L0830555e;
L08305528:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fN == fV)) goto L08305578;
L08305530:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 72));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 72)) + 4);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x00000001u;
    }
    if ((fN == fV)) {
        r3 = 0x00000000u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
    if ((fN != fV)) goto L0830557c;
L08305544:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 40));
    goto L08305580;
L0830554a:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083054fc;
L0830554e:
    r0 = r6;
    r0 = ext_0830679c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830551a;
L08305558:
    r3 = 0xFFFFFFFFu;
    goto L08305568;
L0830555e:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fN == fV)) goto L0830556c;
L08305566:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08305568:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
    goto L08305544;
L0830556c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 72));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 72)) + 4);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fN == fV)) goto L08305566;
L08305578:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
L0830557c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 80));
L08305580:
    r3 = 0x00000E10u;
    r0 = 0x0000003Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r3);
    r3 = r1 - r3 * r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    r0 = r3 - r0 * r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000003Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    if ((fZ || (fN != fV))) goto L08305618;
L083055ac:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x0000003Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L083055b2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L083055b4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x0000003Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08305624;
L083055ba:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r3) - (0x0000003Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L083055c0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
L083055c2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000017u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08305630;
L083055c8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r2 = 0x00000000u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r3 << 2)));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0830560c;
L083055ee:
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 - r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    r2 = r3 + 0x00000001u;
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
    }
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        r3 = r3 + 0x00000001u;
    }
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    }
L0830560c:
    r0 = ext_083068f8(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08305618:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L083055b4;
L0830561c:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    { uint64_t _s = (uint64_t)(r3) + (0x0000003Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000003Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L083055b2;
L08305624:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L083055c2;
L08305628:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x0000003Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000003Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L083055c0;
L08305630:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0830560c;
L08305634:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r2 = 0x00000006u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830560c;
L08305652:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fN) goto L08305664;
L08305658:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
L0830565a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r3 << 2)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    goto L0830560c;
L08305664:
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r2;
    r2 = r3 + 0x0000076Bu;
    r3 = sh_lsl(r2, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08305682;
L08305676:
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r3 = r2 - r1 * r3;
    if (r3 != 0) goto L0830569c;
L08305682:
    r1 = 0x00000190u;
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r3 = r2 - r1 * r3;
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L08305694:
    r3 = r3 + 0x0000016Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    goto L0830565a;
L0830569c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08305694;
    return r0;
}
