/*
 * func_08348554 — S865 CM4 image, flash 0x08348554, 578 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08348554  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08348558  mov r4, r0
 *   0x0834855a  ldrb r0, [r0]
 *   0x0834855c  bl #0x834aef4
 *   0x08348560  ldr r3, [pc, #0x234]
 *   0x08348562  ldrb r2, [r3]
 *   0x08348564  cmp r2, #0
 *   0x08348566  ldrb.w r2, [r3, #0x1bc]
 *   0x0834856a  ite ne
 *   0x0834856c  mov r6, r3
 *   0x0834856e  movs r6, #0
 *   0x08348570  add.w r3, r3, #0x1bc
 *   0x08348574  cmp r2, #0
 *   0x08348576  it ne
 *   0x08348578  mov r6, r3
 *   0x0834857a  mov r5, r0
 *   0x0834857c  cmp r6, #0
 *   0x0834857e  beq #0x8348602
 *   0x08348580  ldrb r3, [r6, #4]
 *   0x08348582  ldr.w sl, [r6, #8]
 *   0x08348586  cmp r3, #3
 *   0x08348588  bhi #0x83485fc
 *   0x0834858a  cmp r3, #0
 *   0x0834858c  beq #0x8348602
 *   0x0834858e  ldrb r0, [r4]
 *   0x08348590  ldrb.w r3, [sl]
 *   0x08348594  ldr.w r8, [pc, #0x214]
 *   0x08348598  cmp r3, r0
 *   0x0834859a  beq #0x8348680
 *   0x0834859c  ldr r2, [pc, #0x1fc]
 *   0x0834859e  movw r3, #0x100c
 *   0x083485a2  ldrb r3, [r2, r3]
 *   0x083485a4  cmp r3, #0
 *   0x083485a6  bne #0x8348680
 *   0x083485a8  ldr r3, [pc, #0x1f4]
 *   0x083485aa  ldr.w sb, [sl, #0x28]
 *   0x083485ae  add.w r0, r0, r0, lsl #1
 *   0x083485b2  add.w r0, r3, r0, lsl #2
 *   0x083485b6  bl #0x83472b8
 *   0x083485ba  cbnz r0, #0x8348606
 *   0x083485bc  ldr.w r7, [r4, #0xfc]
 *   0x083485c0  subs r7, #0
 *   0x083485c2  it ne
 *   0x083485c4  movs r7, #1
 *   0x083485c6  ldrb.w r3, [r8]
 *   0x083485ca  ands r7, r7, #0xff
 *   0x083485ce  add.w r3, r3, #1
 *   0x083485d2  uxtb r3, r3
 *   0x083485d4  ite ne
 *   0x083485d6  movs r6, #0xa
 *   0x083485d8  movs r6, #4
 *   0x083485da  cmp r3, r6
 *   0x083485dc  strb.w r3, [r8]
 *   0x083485e0  blo #0x834860a
 *   0x083485e2  ldrh r0, [r4, #0x16]
 *   0x083485e4  ldr r3, [r4, #0xc]
 *   0x083485e6  str r5, [r4, #0x28]
 *   0x083485e8  sub.w r5, r5, r0, lsl #2
 *   0x083485ec  bic r5, r5, #0xf0000000
 *   0x083485f0  str r5, [r3, #0x5c]
 *   0x083485f2  movs r3, #0
 *   0x083485f4  strh r3, [r4, #0x18]
 *   0x083485f6  strb.w r3, [r8]
 *   0x083485fa  b #0x8348602
 *   0x083485fc  subs r3, #4
 *   0x083485fe  cmp r3, #1
 *   0x08348600  bls #0x83486b8
 *   0x08348602  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08348606  movs r7, #1
 *   0x08348608  b #0x83485c6
 *   0x0834860a  ldrb.w r0, [sl]
 *   0x0834860e  bl #0x834ae68
 *   0x08348612  add.w sb, sb, #0x44
 *   0x08348616  mov r1, r0
 *   0x08348618  bic r0, sb, #0xf0000000
 *   0x0834861c  bl #0x834aa1a
 *   0x08348620  cmp r0, #0
 *   0x08348622  bne #0x83485e2
 *   0x08348624  ldrb.w r3, [r4, #0x40]
 *   0x08348628  cmp r3, #1
 *   0x0834862a  bls #0x8348636
 *   0x0834862c  ldr r3, [pc, #0x174]
 *   0x0834862e  ldrb r3, [r3, #0xf]
 *   0x08348630  cbz r3, #0x8348636
 *   0x08348632  cmp r7, #0
 *   0x08348634  beq #0x83485e2
 *   0x08348636  ldrb.w r0, [r8]
 *   0x0834863a  cbz r0, #0x834865c
 *   0x0834863c  ldrb.w r3, [r4, #0x51]
 *   0x08348640  cbz r3, #0x834865c
 *   0x08348642  cbnz r7, #0x8348654
 *   0x08348644  ldr r3, [pc, #0x15c]
 *   0x08348646  ldrb r3, [r3, #0xc]
 *   0x08348648  cmp r3, #0
 *   0x0834864a  beq #0x8348602
 *   0x0834864c  ldr r3, [pc, #0x158]
 *   0x0834864e  ldrh r3, [r3, #0x2e]
 *   0x08348650  lsls r2, r3, #0x11
 *   0x08348652  bpl #0x8348602
 *   0x08348654  subs r6, r0, #1
 *   0x08348656  strb.w r6, [r8]
 *   0x0834865a  b #0x8348602
 *   0x0834865c  cmp r0, r6
 *   0x0834865e  bhs #0x8348602
 *   0x08348660  subs r6, r6, r0
 *   0x08348662  add.w r5, r5, r6, lsl #2
 *   0x08348666  ldrh r6, [r4, #0x16]
 *   0x08348668  ldr r3, [r4, #0xc]
 *   0x0834866a  bic r5, r5, #0xf0000000
 *   0x0834866e  str r5, [r4, #0x28]
 *   0x08348670  sub.w r5, r5, r6, lsl #2
 *   0x08348674  bic r5, r5, #0xf0000000
 *   0x08348678  str r5, [r3, #0x5c]
 *   0x0834867a  movs r3, #0
 *   0x0834867c  strh r3, [r4, #0x18]
 *   0x0834867e  b #0x8348602
 *   0x08348680  bl #0x835dc08
 *   0x08348684  cbz r0, #0x834869a
 *   0x08348686  ldrh r0, [r4, #0x16]
 *   0x08348688  str r5, [r4, #0x28]
 *   0x0834868a  ldr r3, [r4, #0xc]
 *   0x0834868c  sub.w r5, r5, r0, lsl #2
 *   0x08348690  bic r5, r5, #0xf0000000
 *   0x08348694  str r5, [r3, #0x5c]
 *   0x08348696  movs r3, #0
 *   0x08348698  b #0x83485f6
 *   0x0834869a  ldr r0, [r4, #0x28]
 *   0x0834869c  mov r1, r5
 *   0x0834869e  bl #0x834aa1a
 *   0x083486a2  cmp r0, #0
 *   0x083486a4  beq #0x8348696
 *   0x083486a6  ldr r2, [pc, #0xf4]
 *   0x083486a8  movw r3, #0x100c
 *   0x083486ac  ldrb r3, [r2, r3]
 *   0x083486ae  cmp r3, #0
 *   0x083486b0  bne #0x8348696
 *   0x083486b2  movs r3, #1
 *   0x083486b4  strh r3, [r4, #0x18]
 *   0x083486b6  b #0x8348696
 *   0x083486b8  ldrb.w r0, [sl]
 *   0x083486bc  ldrb r3, [r4]
 *   0x083486be  ldr.w r7, [r6, #0x174]
 *   0x083486c2  cmp r3, r0
 *   0x083486c4  beq #0x8348728
 *   0x083486c6  bl #0x834aef4
 *   0x083486ca  subs r7, #8
 *   0x083486cc  mov r1, r0
 *   0x083486ce  bic r0, r7, #0xf0000000
 *   0x083486d2  bl #0x834aa1a
 *   0x083486d6  cmp r0, #0
 *   0x083486d8  beq #0x8348602
 *   0x083486da  ldrb.w r3, [r4, #0x51]
 *   0x083486de  cbz r3, #0x83486e8
 *   0x083486e0  ldr.w r3, [r4, #0xfc]
 *   0x083486e4  cmp r3, #0
 *   0x083486e6  bne #0x8348602
 *   0x083486e8  ldr r0, [r4, #0xc]
 *   0x083486ea  ldr r2, [pc, #0xc0]
 *   0x083486ec  ldr r3, [r0, #0x50]
 *   0x083486ee  subs r3, r5, r3
 *   0x083486f0  bic r3, r3, #0xf0000000
 *   0x083486f4  cmp.w r3, #0xc80
 *   0x083486f8  blo #0x8348706
 *   0x083486fa  ldrb r3, [r2]
 *   0x083486fc  cmp r3, #3
 *   0x083486fe  bhi #0x8348706
 *   0x08348700  adds r3, #1
 *   0x08348702  strb r3, [r2]
 *   0x08348704  b #0x8348602
 *   0x08348706  str r5, [r4, #0x28]
 *   0x08348708  adds r5, #0x14
 *   0x0834870a  bic r5, r5, #0xf0000000
 *   0x0834870e  str r5, [r0, #0x5c]
 *   0x08348710  movs r1, #0
 *   0x08348712  strb r1, [r2]
 *   0x08348714  ldr r2, [r4, #0xc]
 *   0x08348716  ldrh r0, [r4, #0x16]
 *   0x08348718  ldr r3, [r2, #0x5c]
 *   0x0834871a  sub.w r3, r3, r0, lsl #2
 *   0x0834871e  bic r3, r3, #0xf0000000
 *   0x08348722  str r3, [r2, #0x5c]
 *   0x08348724  strh r1, [r4, #0x18]
 *   0x08348726  b #0x8348602
 *   0x08348728  adds r3, r7, #1
 *   0x0834872a  beq.w #0x8348602
 *   0x0834872e  mov r1, r5
 *   0x08348730  mov r0, r7
 *   0x08348732  bl #0x834aa1a
 *   0x08348736  cbnz r0, #0x8348750
 *   0x08348738  str r5, [r4, #0x28]
 *   0x0834873a  ldr.w r3, [r6, #0x174]
 *   0x0834873e  ldrh r1, [r4, #0x16]
 *   0x08348740  ldr r2, [r4, #0xc]
 *   0x08348742  sub.w r3, r3, r1, lsl #2
 *   0x08348746  bic r3, r3, #0xf0000000
 *   0x0834874a  str r3, [r2, #0x5c]
 *   0x0834874c  strh r0, [r4, #0x18]
 *   0x0834874e  b #0x8348602
 *   0x08348750  ldr.w r0, [r6, #0x178]
 *   0x08348754  mov r1, r5
 *   0x08348756  bl #0x834aa1a
 *   0x0834875a  cbz r0, #0x8348772
 *   0x0834875c  str r5, [r4, #0x28]
 *   0x0834875e  ldrh r1, [r4, #0x16]
 *   0x08348760  ldr.w r3, [r6, #0x174]
 *   0x08348764  ldr r2, [r4, #0xc]
 *   0x08348766  sub.w r3, r3, r1, lsl #2
 *   0x0834876a  bic r3, r3, #0xf0000000
 *   0x0834876e  str r3, [r2, #0x5c]
 *   0x08348770  b #0x834867a
 *   0x08348772  bl #0x835dc08
 *   0x08348776  ldr r2, [r4, #0xc]
 *   0x08348778  ldrh r3, [r4, #0x16]
 *   0x0834877a  cbz r0, #0x834878a
 *   0x0834877c  str r5, [r4, #0x28]
 *   0x0834877e  sub.w r5, r5, r3, lsl #2
 *   0x08348782  bic r5, r5, #0xf0000000
 *   0x08348786  str r5, [r2, #0x5c]
 *   0x08348788  b #0x8348602
 *   0x0834878a  add.w r3, r5, r3, lsl #2
 *   0x0834878e  bic r3, r3, #0xf0000000
 *   0x08348792  str r3, [r4, #0x28]
 *   0x08348794  b #0x8348786
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083472b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834ae68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835dc08(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08348554(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08348554;
L08348554:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_0834aef4(r0, r1, r2, r3);
    r3 = 0x14244D50u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 444));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r3;
    }
    if (fZ) {
        r6 = 0x00000000u;
    }
    r3 = r3 + 0x000001BCu;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r3;
    }
    r5 = r0;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348602;
L08348580:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083485fc;
L0834858a:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348602;
L0834858e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r8 = 0x142450CAu;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348680;
L0834859c:
    r2 = 0x04025B98u;
    r3 = 0x100Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348680;
L083485a8:
    r3 = 0x14245DACu;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 40));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r0 = ext_083472b8(r0, r1, r2, r3);
    if (r0 != 0) goto L08348606;
L083485bc:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 252));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000001u;
    }
L083485c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r7 = (r7 & 0x000000FFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + 0x00000001u;
    r3 = r3 & 0xFFu;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = 0x0000000Au;
    }
    if (fZ) {
        r6 = 0x00000004u;
    }
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    if (!fC) goto L0834860a;
L083485e2:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r5 = r5 - sh_lsl(r0, 2u);
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r5;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r3;
L083485f6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    goto L08348602;
L083485fc:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083486b8;
L08348602:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08348606:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083485c6;
L0834860a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = ext_0834ae68(r0, r1, r2, r3);
    r9 = r9 + 0x00000044u;
    r1 = r0;
    r0 = (r9 & ~0xF0000000u);
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083485e2;
L08348624:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08348636;
L0834862c:
    r3 = 0x14245CB0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    if (r3 == 0) goto L08348636;
L08348632:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083485e2;
L08348636:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    if (r0 == 0) goto L0834865c;
L0834863c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 81));
    if (r3 == 0) goto L0834865c;
L08348642:
    if (r7 != 0) goto L08348654;
L08348644:
    r3 = 0x14245CB0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348602;
L0834864c:
    r3 = 0x0402445Cu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 46));
    r2 = sh_lsl(r3, 0x00000011u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08348602;
L08348654:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r6;
    goto L08348602;
L0834865c:
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08348602;
L08348660:
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r5 = r5 + sh_lsl(r6, 2u);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r5 = r5 - sh_lsl(r6, 2u);
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r5;
L0834867a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r3;
    goto L08348602;
L08348680:
    r0 = ext_0835dc08(r0, r1, r2, r3);
    if (r0 == 0) goto L0834869a;
L08348686:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r5 = r5 - sh_lsl(r0, 2u);
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r5;
L08348696:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083485f6;
L0834869a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r1 = r5;
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348696;
L083486a6:
    r2 = 0x04025B98u;
    r3 = 0x100Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348696;
L083486b2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r3;
    goto L08348696;
L083486b8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 372));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348728;
L083486c6:
    r0 = ext_0834aef4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r0;
    r0 = (r7 & ~0xF0000000u);
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08348602;
L083486da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 81));
    if (r3 == 0) goto L083486e8;
L083486e0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 252));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08348602;
L083486e8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = 0x142450CAu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & ~0xF0000000u);
    { int64_t _d = (int64_t)(r3) - (0x00000C80u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000C80u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08348706;
L083486fa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08348706;
L08348700:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    goto L08348602;
L08348706:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    { uint64_t _s = (uint64_t)(r5) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 92)) = (uint32_t)r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92));
    r3 = r3 - sh_lsl(r0, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r1;
    goto L08348602;
L08348728:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fZ) goto L08348602;
L0834872e:
    r1 = r5;
    r0 = r7;
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    if (r0 != 0) goto L08348750;
L08348738:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 372));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = r3 - sh_lsl(r1, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r0;
    goto L08348602;
L08348750:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 376));
    r1 = r5;
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    if (r0 == 0) goto L08348772;
L0834875c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 372));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = r3 - sh_lsl(r1, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92)) = (uint32_t)r3;
    goto L0834867a;
L08348772:
    r0 = ext_0835dc08(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    if (r0 == 0) goto L0834878a;
L0834877c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r5 = r5 - sh_lsl(r3, 2u);
    r5 = (r5 & ~0xF0000000u);
L08348786:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92)) = (uint32_t)r5;
    goto L08348602;
L0834878a:
    r3 = r5 + sh_lsl(r3, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    goto L08348786;
    return r0;
}
