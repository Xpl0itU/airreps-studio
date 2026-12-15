/*
 * func_082204f0 — S865 CM4 image, flash 0x082204F0, 668 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082204f0  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082204f4  mov r4, r1
 *   0x082204f6  sub sp, #0x24
 *   0x082204f8  mov r7, r0
 *   0x082204fa  cbz r0, #0x82204fe
 *   0x082204fc  cbnz r1, #0x822050a
 *   0x082204fe  ldr r1, [pc, #0x28c]
 *   0x08220500  movs r2, #0
 *   0x08220502  ldr r0, [pc, #0x28c]
 *   0x08220504  bl #0x8309260
 *   0x08220508  b #0x8220584
 *   0x0822050a  ldrh r3, [r1, #4]
 *   0x0822050c  ldr r0, [pc, #0x280]
 *   0x0822050e  ldr r1, [pc, #0x284]
 *   0x08220510  movs r2, #1
 *   0x08220512  bl #0x8309260
 *   0x08220516  ldrb r3, [r7]
 *   0x08220518  str r3, [sp, #0x10]
 *   0x0822051a  ldrb r3, [r7, #1]
 *   0x0822051c  str r3, [sp, #0xc]
 *   0x0822051e  ldrb r3, [r7, #2]
 *   0x08220520  str r3, [sp, #8]
 *   0x08220522  ldrb r3, [r7, #3]
 *   0x08220524  str r3, [sp, #4]
 *   0x08220526  ldrb r3, [r7, #4]
 *   0x08220528  str r3, [sp]
 *   0x0822052a  ldrb r3, [r7, #5]
 *   0x0822052c  ldr r1, [pc, #0x268]
 *   0x0822052e  ldr r0, [pc, #0x260]
 *   0x08220530  movs r2, #6
 *   0x08220532  bl #0x8309260
 *   0x08220536  bl #0x821ec18
 *   0x0822053a  mov r0, r7
 *   0x0822053c  bl #0x8220054
 *   0x08220540  mov r6, r0
 *   0x08220542  cmp r0, #0
 *   0x08220544  bne #0x82205bc
 *   0x08220546  ldr.w sb, [pc, #0x27c]
 *   0x0822054a  str r0, [sp, #0x18]
 *   0x0822054c  strh.w r0, [sp, #0x1c]
 *   0x08220550  mov r5, r0
 *   0x08220552  mov.w r8, #0xc
 *   0x08220556  cmp r5, #4
 *   0x08220558  bne #0x822055e
 *   0x0822055a  movs r6, #0
 *   0x0822055c  b #0x8220570
 *   0x0822055e  mla r6, r8, r5, sb
 *   0x08220562  movs r2, #6
 *   0x08220564  mov r1, r6
 *   0x08220566  add r0, sp, #0x18
 *   0x08220568  bl #0x820c214
 *   0x0822056c  cbnz r0, #0x822058c
 *   0x0822056e  strb r5, [r6, #6]
 *   0x08220570  ldr r1, [pc, #0x228]
 *   0x08220572  ldr r0, [pc, #0x21c]
 *   0x08220574  str r5, [sp]
 *   0x08220576  mov r3, r6
 *   0x08220578  movs r2, #2
 *   0x0822057a  bl #0x8309260
 *   0x0822057e  cbnz r6, #0x8220590
 *   0x08220580  bl #0x821ec48
 *   0x08220584  movs r0, #1
 *   0x08220586  add sp, #0x24
 *   0x08220588  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0822058c  adds r5, #1
 *   0x0822058e  b #0x8220556
 *   0x08220590  movs r2, #6
 *   0x08220592  mov r1, r7
 *   0x08220594  mov r0, r6
 *   0x08220596  bl #0x820c1e6
 *   0x0822059a  mov.w r8, #1
 *   0x0822059e  ldr r5, [r6, #8]
 *   0x082205a0  cbnz r5, #0x82205ee
 *   0x082205a2  mov.w r0, #0x3e8
 *   0x082205a6  bl #0x8309830
 *   0x082205aa  mov r3, r0
 *   0x082205ac  str r0, [r6, #8]
 *   0x082205ae  cbnz r0, #0x82205c2
 *   0x082205b0  mov r2, r0
 *   0x082205b2  ldr r1, [pc, #0x1ec]
 *   0x082205b4  ldr r0, [pc, #0x1d8]
 *   0x082205b6  bl #0x8309260
 *   0x082205ba  b #0x8220580
 *   0x082205bc  mov.w r8, #0
 *   0x082205c0  b #0x822059e
 *   0x082205c2  ldr r1, [pc, #0x1e0]
 *   0x082205c4  ldr r0, [pc, #0x1c8]
 *   0x082205c6  movs r2, #1
 *   0x082205c8  bl #0x8309260
 *   0x082205cc  mov r1, r5
 *   0x082205ce  ldr r0, [r6, #8]
 *   0x082205d0  mov.w r2, #0x3e8
 *   0x082205d4  bl #0x820c1fc
 *   0x082205d8  ldr r5, [r6, #8]
 *   0x082205da  cmp.w r8, #0
 *   0x082205de  beq #0x82205ee
 *   0x082205e0  movs r2, #6
 *   0x082205e2  mov r1, r7
 *   0x082205e4  mov r0, r5
 *   0x082205e6  bl #0x820c1e6
 *   0x082205ea  movs r3, #0x14
 *   0x082205ec  strh r3, [r5, #6]
 *   0x082205ee  ldr r3, [pc, #0x1b8]
 *   0x082205f0  ldrh r7, [r5, #6]
 *   0x082205f2  str r3, [sp, #0x18]
 *   0x082205f4  ldrb r3, [r4]
 *   0x082205f6  ldrb.w ip, [r4, #0x1b]
 *   0x082205fa  add r2, sp, #0x20
 *   0x082205fc  add r3, r2
 *   0x082205fe  mov.w lr, #0x18
 *   0x08220602  ldrb r6, [r3, #-0x8]
 *   0x08220606  movs r2, #0
 *   0x08220608  adds r6, #0xe
 *   0x0822060a  cmp r2, ip
 *   0x0822060c  blo #0x822063c
 *   0x0822060e  ldrb r1, [r4, #0x19]
 *   0x08220610  movs r3, #0
 *   0x08220612  cmp r3, r1
 *   0x08220614  blo #0x822067a
 *   0x08220616  mov r3, r6
 *   0x08220618  ldr r1, [pc, #0x190]
 *   0x0822061a  ldr r0, [pc, #0x174]
 *   0x0822061c  movs r2, #1
 *   0x0822061e  bl #0x8309260
 *   0x08220622  add.w r3, r7, #0x1e
 *   0x08220626  add r3, r6
 *   0x08220628  cmp.w r3, #0x3e8
 *   0x0822062c  ldrh r3, [r5, #6]
 *   0x0822062e  bls #0x8220690
 *   0x08220630  ldr r1, [pc, #0x17c]
 *   0x08220632  ldr r0, [pc, #0x15c]
 *   0x08220634  movs r2, #1
 *   0x08220636  bl #0x8309260
 *   0x0822063a  b #0x8220580
 *   0x0822063c  ldr r3, [r4, #0x20]
 *   0x0822063e  lsls r1, r2, #5
 *   0x08220640  add.w r0, r3, r2, lsl #5
 *   0x08220644  ldrb r1, [r3, r1]
 *   0x08220646  ldrb.w r8, [r0, #0x19]
 *   0x0822064a  add r3, sp, #0x20
 *   0x0822064c  add r1, r3
 *   0x0822064e  adds r6, #6
 *   0x08220650  ldrb r3, [r1, #-0x8]
 *   0x08220654  add r6, r3
 *   0x08220656  movs r3, #0
 *   0x08220658  cmp r3, r8
 *   0x0822065a  blo #0x8220660
 *   0x0822065c  adds r2, #1
 *   0x0822065e  b #0x822060a
 *   0x08220660  ldr r1, [r0, #0x1c]
 *   0x08220662  mla r1, lr, r3, r1
 *   0x08220666  add.w sb, sp, #0x20
 *   0x0822066a  ldrb r1, [r1, #4]
 *   0x0822066c  add r1, sb
 *   0x0822066e  adds r3, #1
 *   0x08220670  ldrb r1, [r1, #-0x8]
 *   0x08220674  adds r1, #2
 *   0x08220676  add r6, r1
 *   0x08220678  b #0x8220658
 *   0x0822067a  ldr r0, [r4, #0x1c]
 *   0x0822067c  lsls r2, r3, #5
 *   0x0822067e  adds r3, #1
 *   0x08220680  ldrb r2, [r0, r2]
 *   0x08220682  add r0, sp, #0x20
 *   0x08220684  add r2, r0
 *   0x08220686  ldrb r2, [r2, #-0x8]
 *   0x0822068a  adds r2, #2
 *   0x0822068c  add r6, r2
 *   0x0822068e  b #0x8220612
 *   0x08220690  ldrb.w r8, [r5, #8]
 *   0x08220694  ldr r1, [pc, #0x11c]
 *   0x08220696  ldr r0, [pc, #0xf8]
 *   0x08220698  add.w r8, r8, #1
 *   0x0822069c  uxtb.w r8, r8
 *   0x082206a0  movs r2, #2
 *   0x082206a2  strb.w r8, [r5, #8]
 *   0x082206a6  str r3, [sp]
 *   0x082206a8  mov r3, r8
 *   0x082206aa  bl #0x8309260
 *   0x082206ae  ldrh r0, [r5, #6]
 *   0x082206b0  add.w sb, r5, r0
 *   0x082206b4  mov r1, r4
 *   0x082206b6  mov r0, sb
 *   0x082206b8  bl #0x82200bc
 *   0x082206bc  ldrh r3, [r4, #0x14]
 *   0x082206be  strh r3, [r0]
 *   0x082206c0  ldrh r3, [r4, #0x16]
 *   0x082206c2  strh r3, [r0, #2]
 *   0x082206c4  ldrb r3, [r4, #0x19]
 *   0x082206c6  strb r3, [r0, #4]
 *   0x082206c8  ldrb r3, [r4, #0x1b]
 *   0x082206ca  strb r3, [r0, #5]
 *   0x082206cc  strb.w r8, [r0, #6]
 *   0x082206d0  ldr r2, [r4, #0x20]
 *   0x082206d2  ldrb r1, [r4, #0x1b]
 *   0x082206d4  mov r6, r0
 *   0x082206d6  adds r0, #0xe
 *   0x082206d8  bl #0x82201ac
 *   0x082206dc  ldrb r3, [r4, #0x19]
 *   0x082206de  ldr r1, [pc, #0xd8]
 *   0x082206e0  mov r7, r0
 *   0x082206e2  movs r2, #1
 *   0x082206e4  ldr r0, [pc, #0xa8]
 *   0x082206e6  bl #0x8309260
 *   0x082206ea  ldrb r3, [r4, #0x19]
 *   0x082206ec  cbnz r3, #0x8220728
 *   0x082206ee  sub.w r0, r7, sb
 *   0x082206f2  strh.w r0, [r6, #7]
 *   0x082206f6  ldrh.w sb, [r5, #6]
 *   0x082206fa  uxtah r0, sb, r0
 *   0x082206fe  strh r0, [r5, #6]
 *   0x08220700  ldrh.w r2, [r6, #7]
 *   0x08220704  ldrh r3, [r5, #6]
 *   0x08220706  str r2, [sp, #4]
 *   0x08220708  ldrb r2, [r5, #8]
 *   0x0822070a  str r2, [sp]
 *   0x0822070c  ldr r1, [pc, #0xac]
 *   0x0822070e  ldr r0, [pc, #0x80]
 *   0x08220710  movs r2, #3
 *   0x08220712  bl #0x8309260
 *   0x08220716  ldrh r3, [r5, #6]
 *   0x08220718  cmp.w r3, #0x3e8
 *   0x0822071c  bls #0x8220784
 *   0x0822071e  bl #0x821ec48
 *   0x08220722  ldr r1, [pc, #0x9c]
 *   0x08220724  movs r2, #0
 *   0x08220726  b #0x8220502
 *   0x08220728  mov.w sl, #0
 *   0x0822072c  ldr.w r8, [r4, #0x1c]
 *   0x08220730  ldr.w fp, [pc, #0x94]
 *   0x08220734  mov r0, sl
 *   0x08220736  ldrb r2, [r4, #0x19]
 *   0x08220738  ldr r3, [pc, #0x54]
 *   0x0822073a  cmp r2, sl
 *   0x0822073c  bhi #0x822074e
 *   0x0822073e  sub.w r0, r0, sb
 *   0x08220742  strh.w r0, [r6, #7]
 *   0x08220746  ldrh r3, [r5, #6]
 *   0x08220748  uxtah r0, r3, r0
 *   0x0822074c  b #0x82206fe
 *   0x0822074e  mov r0, r3
 *   0x08220750  movs r2, #0
 *   0x08220752  mov r1, fp
 *   0x08220754  bl #0x8309260
 *   0x08220758  mov r1, r8
 *   0x0822075a  mov r0, r7
 *   0x0822075c  bl #0x82200bc
 *   0x08220760  ldrb.w r2, [r8, #0x1a]
 *   0x08220764  strb r2, [r0]
 *   0x08220766  ldrb.w r2, [r8, #0x18]
 *   0x0822076a  strb r2, [r0, #1]
 *   0x0822076c  ldr.w r2, [r8, #0x1c]
 *   0x08220770  ldrb.w r1, [r8, #0x1a]
 *   0x08220774  adds r0, #2
 *   0x08220776  bl #0x82201ac
 *   0x0822077a  add.w sl, sl, #1
 *   0x0822077e  add.w r8, r8, #0x20
 *   0x08220782  b #0x8220736
 *   0x08220784  bl #0x821ec48
 *   0x08220788  movs r0, #0
 *   0x0822078a  b #0x8220586
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08220054(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082200bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082201ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082204f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082204f0;
L082204f0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r7 = r0;
    if (r0 == 0) goto L082204fe;
L082204fc:
    if (r1 != 0) goto L0822050a;
L082204fe:
    r1 = 0x060839E1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08220502:
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08220584;
L0822050a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = 0x08338C88u;
    r1 = 0x06083A27u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    r1 = 0x06083A7Cu;
    r0 = 0x08338C88u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821ec18(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08220054(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082205bc;
L08220546:
    r9 = 0x142347A0u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r0;
    r5 = r0;
    r8 = 0x0000000Cu;
L08220556:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822055e;
L0822055a:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08220570;
L0822055e:
    r6 = r8 * r5 + r9;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L0822058c;
L0822056e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6)) = (uint8_t)r5;
L08220570:
    r1 = 0x06083AD5u;
    r0 = 0x08338C88u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r6 != 0) goto L08220590;
L08220580:
    r0 = ext_0821ec48(r0, r1, r2, r3);
L08220584:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08220586:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822058c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08220556;
L08220590:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r8 = 0x00000001u;
L0822059e:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r5 != 0) goto L082205ee;
L082205a2:
    r0 = 0x000003E8u;
    r0 = ext_08309830(r0, r1, r2, r3);
    r3 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r0;
    if (r0 != 0) goto L082205c2;
L082205b0:
    r2 = r0;
    r1 = 0x06083B25u;
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08220580;
L082205bc:
    r8 = 0x00000000u;
    goto L0822059e;
L082205c2:
    r1 = 0x06083B6Bu;
    r0 = 0x08338C88u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x000003E8u;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082205ee;
L082205e0:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r5;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint16_t)r3;
L082205ee:
    r3 = 0x11050300u;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r3 = r3 + r2;
    lr_ = 0x00000018u;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -8));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0822060a:
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822063c;
L0822060e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08220612:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822067a;
L08220616:
    r3 = r6;
    r1 = 0x06083BC0u;
    r0 = 0x08338C88u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = r7 + 0x0000001Eu;
    r3 = r3 + r6;
    { int64_t _d = (int64_t)(r3) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000003E8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if ((!fC || fZ)) goto L08220690;
L08220630:
    r1 = 0x06083C0Cu;
    r0 = 0x08338C88u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08220580;
L0822063c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r1 = sh_lsl(r2, 0x00000005u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r3 + sh_lsl(r2, 5u);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25));
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r1 = r1 + r3;
    { uint64_t _s = (uint64_t)(r6) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    r6 = r6 + r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08220658:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08220660;
L0822065c:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0822060a;
L08220660:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28));
    r1 = lr_ * r3 + r1;
    r9 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r1 = r1 + r9;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    { uint64_t _s = (uint64_t)(r1) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r6 = r6 + r1;
    goto L08220658;
L0822067a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = sh_lsl(r3, 0x00000005u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2));
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r2 = r2 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    { uint64_t _s = (uint64_t)(r2) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = r6 + r2;
    goto L08220612;
L08220690:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x06083C5Au;
    r0 = 0x08338C88u;
    r8 = r8 + 0x00000001u;
    r8 = r8 & 0xFFu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r8;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r9 = r5 + r0;
    r1 = r4;
    r0 = r9;
    r0 = ext_082200bc(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r8;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    r6 = r0;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082201ac(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r1 = 0x06083CB8u;
    r7 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    if (r3 != 0) goto L08220728;
L082206ee:
    r0 = r7 - r9;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7)) = (uint16_t)r0;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = r9 + (r0 & 0xFFFFu);
L082206fe:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint16_t)r0;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r1 = 0x06083D73u;
    r0 = 0x08338C88u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r3) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000003E8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08220784;
L0822071e:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r1 = 0x06083DE2u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08220502;
L08220728:
    r10 = 0x00000000u;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r11 = 0x06083D16u;
    r0 = r10;
L08220736:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = 0x08338C88u;
    { int64_t _d = (int64_t)(r2) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r10)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822074e;
L0822073e:
    r0 = r0 - r9;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7)) = (uint16_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = r3 + (r0 & 0xFFFFu);
    goto L082206fe;
L0822074e:
    r0 = r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r8;
    r0 = r7;
    r0 = ext_082200bc(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 26));
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082201ac(r0, r1, r2, r3);
    r10 = r10 + 0x00000001u;
    r8 = r8 + 0x00000020u;
    goto L08220736;
L08220784:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08220586;
    return r0;
}
