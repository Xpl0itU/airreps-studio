/*
 * func_083453c0 — S865 CM4 image, flash 0x083453C0, 716 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x083453c0  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x083453c4  movs r6, #0
 *   0x083453c6  mov sl, r3
 *   0x083453c8  str r6, [r3]
 *   0x083453ca  movw r3, #0x55aa
 *   0x083453ce  cmp.w r3, r0, lsr #16
 *   0x083453d2  sub sp, #0x7c
 *   0x083453d4  mov sb, r0
 *   0x083453d6  mov r4, r1
 *   0x083453d8  mov r8, r2
 *   0x083453da  bne.w #0x834567c
 *   0x083453de  cmp r1, #0
 *   0x083453e0  beq.w #0x834567c
 *   0x083453e4  uxtb r7, r0
 *   0x083453e6  add.w r1, sp, #0x1b
 *   0x083453ea  mov r0, r7
 *   0x083453ec  bl #0x83451e8
 *   0x083453f0  movs r3, #0x38
 *   0x083453f2  muls r3, r7, r3
 *   0x083453f4  str r3, [sp, #0x10]
 *   0x083453f6  ldr r3, [pc, #0x294]
 *   0x083453f8  ldr r2, [sp, #0x10]
 *   0x083453fa  ldr r3, [r3]
 *   0x083453fc  str r0, [sp, #0xc]
 *   0x083453fe  add r3, r2
 *   0x08345400  ldrb.w r2, [r3, #0x34]
 *   0x08345404  cmp r2, #1
 *   0x08345406  bne.w #0x8345680
 *   0x0834540a  ubfx r2, sb, #8, #8
 *   0x0834540e  str r2, [sp, #0x14]
 *   0x08345410  ldr r1, [pc, #0x27c]
 *   0x08345412  ldr r0, [sp, #0x14]
 *   0x08345414  movs r2, #0x68
 *   0x08345416  mla r2, r2, r0, r1
 *   0x0834541a  ldr r2, [r2, #0x60]
 *   0x0834541c  cmp r2, #0
 *   0x0834541e  beq.w #0x8345684
 *   0x08345422  mov fp, r6
 *   0x08345424  adds r2, r4, #4
 *   0x08345426  cmp fp, r8
 *   0x08345428  bne #0x8345492
 *   0x0834542a  ldr r2, [r3, #8]
 *   0x0834542c  cmp r2, #0
 *   0x0834542e  beq.w #0x8345624
 *   0x08345432  movs r2, #0
 *   0x08345434  str r2, [sp, #0x20]
 *   0x08345436  str r2, [sp, #0x28]
 *   0x08345438  ldr r2, [r3, #0x1c]
 *   0x0834543a  cmp r2, #0
 *   0x0834543c  beq #0x834550a
 *   0x0834543e  ldr.w fp, [pc, #0x264]
 *   0x08345442  str.w fp, [sp, #0x50]
 *   0x08345446  add r2, sp, #0x30
 *   0x08345448  str.w fp, [sp, #0x74]
 *   0x0834544c  str r2, [sp, #0x20]
 *   0x0834544e  add r1, sp, #0x54
 *   0x08345450  movs r2, #0x20
 *   0x08345452  strd r1, r2, [sp, #0x28]
 *   0x08345456  str r2, [sp, #0x24]
 *   0x08345458  ldr r2, [r3, #0x1c]
 *   0x0834545a  ldr r3, [r3, #0x24]
 *   0x0834545c  str r3, [sp, #4]
 *   0x0834545e  add r3, sp, #0x28
 *   0x08345460  mov r5, r2
 *   0x08345462  str r3, [sp]
 *   0x08345464  mov r2, r8
 *   0x08345466  add r3, sp, #0x20
 *   0x08345468  mov r1, r4
 *   0x0834546a  mov r0, sb
 *   0x0834546c  blx r5
 *   0x0834546e  ldr r3, [sp, #0x50]
 *   0x08345470  cmp r3, fp
 *   0x08345472  bne #0x834547a
 *   0x08345474  ldr r2, [sp, #0x74]
 *   0x08345476  cmp r2, r3
 *   0x08345478  beq #0x834549e
 *   0x0834547a  ldr r2, [pc, #0x218]
 *   0x0834547c  cmp r3, r2
 *   0x0834547e  bne.w #0x8345688
 *   0x08345482  ldr r0, [sp, #0x74]
 *   0x08345484  cmp r0, r3
 *   0x08345486  ite ne
 *   0x08345488  movs r0, #0xf
 *   0x0834548a  movs r0, #0x12
 *   0x0834548c  add sp, #0x7c
 *   0x0834548e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08345492  ldr.w r1, [r2, fp, lsl #3]
 *   0x08345496  add.w fp, fp, #1
 *   0x0834549a  add r6, r1
 *   0x0834549c  b #0x8345426
 *   0x0834549e  ldr r3, [sp, #0x24]
 *   0x083454a0  cmp r3, #0x20
 *   0x083454a2  bhi.w #0x8345688
 *   0x083454a6  ldr r2, [sp, #0x2c]
 *   0x083454a8  cmp r2, #0x20
 *   0x083454aa  bhi.w #0x8345688
 *   0x083454ae  add.w sb, r3, r2
 *   0x083454b2  add sb, r6
 *   0x083454b4  ldr r3, [pc, #0x1d4]
 *   0x083454b6  ldr r2, [sp, #0x10]
 *   0x083454b8  ldr r3, [r3]
 *   0x083454ba  add r3, r2
 *   0x083454bc  ldrb.w r3, [r3, #0x34]
 *   0x083454c0  cmp r3, #2
 *   0x083454c2  bne #0x8345524
 *   0x083454c4  ldr r1, [sp, #0x20]
 *   0x083454c6  cbz r1, #0x83454dc
 *   0x083454c8  ldrb.w r2, [sp, #0x1b]
 *   0x083454cc  ldr r3, [pc, #0x1c8]
 *   0x083454ce  ldrb.w r0, [sp, #0xc]
 *   0x083454d2  ldr.w r3, [r3, r2, lsl #2]
 *   0x083454d6  ldr r2, [sp, #0x24]
 *   0x083454d8  ldr r3, [r3, #0xc]
 *   0x083454da  blx r3
 *   0x083454dc  ldrb.w sb, [sp, #0xc]
 *   0x083454e0  ldr.w sl, [pc, #0x1b4]
 *   0x083454e4  movs r7, #0
 *   0x083454e6  cmp r7, r8
 *   0x083454e8  add.w r4, r4, #8
 *   0x083454ec  bne #0x834550e
 *   0x083454ee  ldr r1, [sp, #0x28]
 *   0x083454f0  cbz r1, #0x8345506
 *   0x083454f2  ldrb.w r2, [sp, #0x1b]
 *   0x083454f6  ldr r3, [pc, #0x1a0]
 *   0x083454f8  ldrb.w r0, [sp, #0xc]
 *   0x083454fc  ldr.w r3, [r3, r2, lsl #2]
 *   0x08345500  ldr r2, [sp, #0x2c]
 *   0x08345502  ldr r3, [r3, #0xc]
 *   0x08345504  blx r3
 *   0x08345506  uxtb r0, r6
 *   0x08345508  b #0x834548c
 *   0x0834550a  mov sb, r6
 *   0x0834550c  b #0x83454b4
 *   0x0834550e  ldrb.w r3, [sp, #0x1b]
 *   0x08345512  ldr.w r3, [sl, r3, lsl #2]
 *   0x08345516  ldrd r1, r2, [r4, #-0x8]
 *   0x0834551a  ldr r3, [r3, #0xc]
 *   0x0834551c  mov r0, sb
 *   0x0834551e  blx r3
 *   0x08345520  adds r7, #1
 *   0x08345522  b #0x83454e6
 *   0x08345524  ldr r3, [pc, #0x174]
 *   0x08345526  ldr r3, [r3, #4]
 *   0x08345528  ubfx r3, r3, #0, #9
 *   0x0834552c  cbnz r3, #0x8345540
 *   0x0834552e  bl #0x8366278
 *   0x08345532  cmp r0, #1
 *   0x08345534  beq #0x8345540
 *   0x08345536  mrs r3, basepri_max
 *   0x0834553a  cbnz r3, #0x8345540
 *   0x0834553c  bl #0x8366928
 *   0x08345540  add r0, sp, #0x1c
 *   0x08345542  bl #0x83456a8
 *   0x08345546  mov r1, sb
 *   0x08345548  mov r0, r7
 *   0x0834554a  bl #0x8345310
 *   0x0834554e  cbnz r0, #0x834558a
 *   0x08345550  ldr r1, [sp, #0x14]
 *   0x08345552  ldr r3, [pc, #0x13c]
 *   0x08345554  ldr r0, [sp, #0x1c]
 *   0x08345556  movs r2, #0x68
 *   0x08345558  mla r3, r2, r1, r3
 *   0x0834555c  movs r2, #1
 *   0x0834555e  str r2, [r3, #0x58]
 *   0x08345560  bl #0x83456c4
 *   0x08345564  ldr r3, [pc, #0x134]
 *   0x08345566  ldr r3, [r3, #4]
 *   0x08345568  ubfx r3, r3, #0, #9
 *   0x0834556c  cbnz r3, #0x8345580
 *   0x0834556e  bl #0x8366278
 *   0x08345572  cmp r0, #1
 *   0x08345574  beq #0x8345580
 *   0x08345576  mrs r3, basepri_max
 *   0x0834557a  cbnz r3, #0x8345580
 *   0x0834557c  bl #0x8366898
 *   0x08345580  movs r3, #0
 *   0x08345582  str.w r3, [sl]
 *   0x08345586  movs r0, #0xd
 *   0x08345588  b #0x834548c
 *   0x0834558a  str r0, [sp, #0x10]
 *   0x0834558c  ldr r0, [sp, #0x1c]
 *   0x0834558e  bl #0x83456c4
 *   0x08345592  ldr r1, [sp, #0x20]
 *   0x08345594  ldr r2, [sp, #0x10]
 *   0x08345596  cbz r1, #0x83455a2
 *   0x08345598  ldr r3, [sp, #0x24]
 *   0x0834559a  mov r0, r7
 *   0x0834559c  bl #0x83452ac
 *   0x083455a0  mov r2, r0
 *   0x083455a2  mov.w sb, #0
 *   0x083455a6  cmp sb, r8
 *   0x083455a8  add.w r4, r4, #8
 *   0x083455ac  bne #0x8345612
 *   0x083455ae  ldr r1, [sp, #0x28]
 *   0x083455b0  cbz r1, #0x83455ba
 *   0x083455b2  ldr r3, [sp, #0x2c]
 *   0x083455b4  mov r0, r7
 *   0x083455b6  bl #0x83452ac
 *   0x083455ba  ldr r4, [pc, #0xdc]
 *   0x083455bc  ldrb.w r3, [sp, #0x1b]
 *   0x083455c0  ldrb.w r5, [sp, #0xc]
 *   0x083455c4  ldr.w r3, [r4, r3, lsl #2]
 *   0x083455c8  mov r0, r5
 *   0x083455ca  ldr r3, [r3, #0x24]
 *   0x083455cc  blx r3
 *   0x083455ce  cmp r0, #0
 *   0x083455d0  bne.w #0x834548c
 *   0x083455d4  mov r0, r7
 *   0x083455d6  bl #0x8345354
 *   0x083455da  ldr r3, [pc, #0xc0]
 *   0x083455dc  ldr r3, [r3, #4]
 *   0x083455de  ubfx r3, r3, #0, #9
 *   0x083455e2  cbnz r3, #0x83455f6
 *   0x083455e4  bl #0x8366278
 *   0x083455e8  cmp r0, #1
 *   0x083455ea  beq #0x83455f6
 *   0x083455ec  mrs r3, basepri_max
 *   0x083455f0  cbnz r3, #0x83455f6
 *   0x083455f2  bl #0x8366898
 *   0x083455f6  ldrb.w r3, [sp, #0x1b]
 *   0x083455fa  ldr.w r3, [r4, r3, lsl #2]
 *   0x083455fe  ldr r3, [r3, #0x28]
 *   0x08345600  mov r0, r5
 *   0x08345602  blx r3
 *   0x08345604  cmp r0, #0
 *   0x08345606  bne.w #0x834548c
 *   0x0834560a  str.w r6, [sl]
 *   0x0834560e  movs r0, #0
 *   0x08345610  b #0x834548c
 *   0x08345612  ldrd r1, r3, [r4, #-0x8]
 *   0x08345616  mov r0, r7
 *   0x08345618  bl #0x83452ac
 *   0x0834561c  add.w sb, sb, #1
 *   0x08345620  mov r2, r0
 *   0x08345622  b #0x83455a6
 *   0x08345624  add r0, sp, #0x1c
 *   0x08345626  bl #0x83456a8
 *   0x0834562a  cmp.w fp, #1
 *   0x0834562e  ldrb.w r5, [sp, #0xc]
 *   0x08345632  ldr r7, [pc, #0x64]
 *   0x08345634  bne #0x834566c
 *   0x08345636  ldrb.w r3, [sp, #0x1b]
 *   0x0834563a  ldr.w r3, [r7, r3, lsl #2]
 *   0x0834563e  ldrd r1, r2, [r4]
 *   0x08345642  ldr r3, [r3, #0x30]
 *   0x08345644  mov r0, r5
 *   0x08345646  blx r3
 *   0x08345648  ldr r0, [sp, #0x1c]
 *   0x0834564a  bl #0x83456c4
 *   0x0834564e  ldrb.w r3, [sp, #0x1b]
 *   0x08345652  ldr.w r3, [r7, r3, lsl #2]
 *   0x08345656  mov r0, r5
 *   0x08345658  ldr r3, [r3, #0x24]
 *   0x0834565a  blx r3
 *   0x0834565c  cmp r0, #0
 *   0x0834565e  bne.w #0x834548c
 *   0x08345662  ldrb.w r3, [sp, #0x1b]
 *   0x08345666  ldr.w r3, [r7, r3, lsl #2]
 *   0x0834566a  b #0x83455fe
 *   0x0834566c  ldr r1, [pc, #0x30]
 *   0x0834566e  movw r2, #0x81c
 *   0x08345672  add.w r0, r1, #0x2c
 *   0x08345676  bl #0x83665f8
 *   0x0834567a  b #0x8345648
 *   0x0834567c  movs r0, #2
 *   0x0834567e  b #0x834548c
 *   0x08345680  movs r0, #1
 *   0x08345682  b #0x834548c
 *   0x08345684  movs r0, #0xe
 *   0x08345686  b #0x834548c
 *   0x08345688  movs r0, #0xf
 *   0x0834568a  b #0x834548c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083451e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083452ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345354(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083456a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083456c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083665f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366928(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_083453c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083453c0;
L083453c0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r6;
    r3 = 0x55AAu;
    { int64_t _d = (int64_t)(r3) - (sh_lsr(r0, 16u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsr(r0, 16u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r4 = r1;
    r8 = r2;
    if (!fZ) goto L0834567c;
L083453de:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834567c;
L083453e4:
    r7 = r0 & 0xFFu;
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x0000001Bu;
    r0 = r7;
    r0 = ext_083451e8(r0, r1, r2, r3);
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = 0x14206DB0u;
    r2 = *(volatile uint32_t *)((_frame + 880));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r0;
    r3 = r3 + r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345680;
L0834540a:
    r2 = (r9 >> 8) & 0x000000FFu;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r2;
    r1 = 0x1422F844u;
    r0 = *(volatile uint32_t *)((_frame + 884));
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r0 + r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 96));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345684;
L08345422:
    r11 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L08345426:
    { int64_t _d = (int64_t)(r11) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r8)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345492;
L0834542a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345624;
L08345432:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834550a;
L0834543e:
    r11 = 0xDEADBEEFu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r11;
    r2 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000030u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000054u;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 904)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 904)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000028u;
    r5 = r2;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r2 = r8;
    r3 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000020u;
    r1 = r4;
    r0 = r9;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r5)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834547a;
L08345474:
    r2 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834549e;
L0834547a:
    r2 = 0x57697265u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345688;
L08345482:
    r0 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x0000000Fu;
    }
    if (fZ) {
        r0 = 0x00000012u;
    }
L0834548c:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08345492:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r11 << 3)));
    r11 = r11 + 0x00000001u;
    r6 = r6 + r1;
    goto L08345426;
L0834549e:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08345688;
L083454a6:
    r2 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r2) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000020u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08345688;
L083454ae:
    r9 = r3 + r2;
    r9 = r9 + r6;
L083454b4:
    r3 = 0x14206DB0u;
    r2 = *(volatile uint32_t *)((_frame + 880));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345524;
L083454c4:
    r1 = *(volatile uint32_t *)((_frame + 896));
    if (r1 == 0) goto L083454dc;
L083454c8:
    r2 = *(volatile uint8_t *)((_frame + 891));
    r3 = 0x0830E3A8u;
    r0 = *(volatile uint8_t *)((_frame + 876));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r2 = *(volatile uint32_t *)((_frame + 900));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L083454dc:
    r9 = *(volatile uint8_t *)((_frame + 876));
    r10 = 0x0830E3A8u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083454e6:
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000008u;
    if (!fZ) goto L0834550e;
L083454ee:
    r1 = *(volatile uint32_t *)((_frame + 904));
    if (r1 == 0) goto L08345506;
L083454f2:
    r2 = *(volatile uint8_t *)((_frame + 891));
    r3 = 0x0830E3A8u;
    r0 = *(volatile uint8_t *)((_frame + 876));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r2 = *(volatile uint32_t *)((_frame + 908));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08345506:
    r0 = r6 & 0xFFu;
    goto L0834548c;
L0834550a:
    r9 = r6;
    goto L083454b4;
L0834550e:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + (r3 << 2)));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + -8)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = r9;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L083454e6;
L08345524:
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L08345540;
L0834552e:
    r0 = ext_08366278(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345540;
L08345536:
    r3 = 0; /* mrs basepri_max: modelled 0 */
    if (r3 != 0) goto L08345540;
L0834553c:
    r0 = ext_08366928(r0, r1, r2, r3);
L08345540:
    r0 = (uint32_t)(uintptr_t)(_frame + 864) + 0x0000001Cu;
    r0 = ext_083456a8(r0, r1, r2, r3);
    r1 = r9;
    r0 = r7;
    r0 = ext_08345310(r0, r1, r2, r3);
    if (r0 != 0) goto L0834558a;
L08345550:
    r1 = *(volatile uint32_t *)((_frame + 884));
    r3 = 0x1422F844u;
    r0 = *(volatile uint32_t *)((_frame + 892));
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r1 + r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
    r0 = ext_083456c4(r0, r1, r2, r3);
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L08345580;
L0834556e:
    r0 = ext_08366278(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345580;
L08345576:
    r3 = 0; /* mrs basepri_max: modelled 0 */
    if (r3 != 0) goto L08345580;
L0834557c:
    r0 = ext_08366898(r0, r1, r2, r3);
L08345580:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L0834558a:
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 892));
    r0 = ext_083456c4(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 896));
    r2 = *(volatile uint32_t *)((_frame + 880));
    if (r1 == 0) goto L083455a2;
L08345598:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r0 = r7;
    r0 = ext_083452ac(r0, r1, r2, r3);
    r2 = r0;
L083455a2:
    r9 = 0x00000000u;
L083455a6:
    { int64_t _d = (int64_t)(r9) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r8)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000008u;
    if (!fZ) goto L08345612;
L083455ae:
    r1 = *(volatile uint32_t *)((_frame + 904));
    if (r1 == 0) goto L083455ba;
L083455b2:
    r3 = *(volatile uint32_t *)((_frame + 908));
    r0 = r7;
    r0 = ext_083452ac(r0, r1, r2, r3);
L083455ba:
    r4 = 0x0830E3A8u;
    r3 = *(volatile uint8_t *)((_frame + 891));
    r5 = *(volatile uint8_t *)((_frame + 876));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
    r0 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834548c;
L083455d4:
    r0 = r7;
    r0 = ext_08345354(r0, r1, r2, r3);
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L083455f6;
L083455e4:
    r0 = ext_08366278(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083455f6;
L083455ec:
    r3 = 0; /* mrs basepri_max: modelled 0 */
    if (r3 != 0) goto L083455f6;
L083455f2:
    r0 = ext_08366898(r0, r1, r2, r3);
L083455f6:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
L083455fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834548c;
L0834560a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345612:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + -8)) + 4);
    r0 = r7;
    r0 = ext_083452ac(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
    r2 = r0;
    goto L083455a6;
L08345624:
    r0 = (uint32_t)(uintptr_t)(_frame + 864) + 0x0000001Cu;
    r0 = ext_083456a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000001u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint8_t *)((_frame + 876));
    r7 = 0x0830E3A8u;
    if (!fZ) goto L0834566c;
L08345636:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 2)));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08345648:
    r0 = *(volatile uint32_t *)((_frame + 892));
    r0 = ext_083456c4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 2)));
    r0 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834548c;
L08345662:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 2)));
    goto L083455fe;
L0834566c:
    r1 = 0x06018A45u;
    r2 = 0x081Cu;
    r0 = r1 + 0x0000002Cu;
    r0 = ext_083665f8(r0, r1, r2, r3);
    goto L08345648;
L0834567c:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345680:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345684:
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345688:
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
    return r0;
}
