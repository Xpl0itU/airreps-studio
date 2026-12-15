/*
 * func_08263328 — S865 CM4 image, flash 0x08263328, 582 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08263328  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0826332c  sub sp, #0xc4
 *   0x0826332e  mov r7, r1
 *   0x08263330  mov r6, r2
 *   0x08263332  mov r5, r3
 *   0x08263334  mov r8, r0
 *   0x08263336  bl #0x8205bac
 *   0x0826333a  strb.w r0, [sp, #0x4f]
 *   0x0826333e  add.w r0, r0, r0, lsl #1
 *   0x08263342  lsls r0, r0, #1
 *   0x08263344  bl #0x8309830
 *   0x08263348  mov sb, r0
 *   0x0826334a  cmp r0, #0
 *   0x0826334c  beq #0x82633d4
 *   0x0826334e  add.w r1, sp, #0x4f
 *   0x08263352  bl #0x8205c14
 *   0x08263356  mov.w r3, #0x5000500
 *   0x0826335a  movs r4, #0
 *   0x0826335c  str r3, [sp, #0x50]
 *   0x0826335e  movs r3, #1
 *   0x08263360  strd r4, r4, [sp, #0x54]
 *   0x08263364  strb.w r3, [sp, #0x55]
 *   0x08263368  movs r3, #7
 *   0x0826336a  str.w r4, [sp, #0x5b]
 *   0x0826336e  strb.w r3, [sp, #0x5d]
 *   0x08263372  ldrb.w r3, [sp, #0x4f]
 *   0x08263376  cmp r3, #0
 *   0x08263378  bne #0x8263418
 *   0x0826337a  cmp.w sb, #0
 *   0x0826337e  bne #0x8263422
 *   0x08263380  movs r2, #0x20
 *   0x08263382  movs r1, #0
 *   0x08263384  add r0, sp, #0x80
 *   0x08263386  bl #0x82665c0
 *   0x0826338a  movs r4, #0x1f
 *   0x0826338c  movs r2, #0x20
 *   0x0826338e  movs r1, #0
 *   0x08263390  add r0, sp, #0xa0
 *   0x08263392  strb.w r4, [sp, #0x80]
 *   0x08263396  bl #0x82665c0
 *   0x0826339a  strb.w r4, [sp, #0xa0]
 *   0x0826339e  bl #0x821e998
 *   0x082633a2  movs r3, #0
 *   0x082633a4  strd r3, r3, [sp, #0x60]
 *   0x082633a8  strd r3, r3, [sp, #0x68]
 *   0x082633ac  sub.w r3, r8, #0x20
 *   0x082633b0  uxth r3, r3
 *   0x082633b2  movw r2, #0x3fe0
 *   0x082633b6  cmp r3, r2
 *   0x082633b8  bhi #0x82633d0
 *   0x082633ba  sub.w r3, r7, #0x20
 *   0x082633be  uxth r3, r3
 *   0x082633c0  cmp r3, r2
 *   0x082633c2  bhi #0x82633d0
 *   0x082633c4  cmp r8, r7
 *   0x082633c6  bhi #0x82633d0
 *   0x082633c8  cbz r6, #0x826342a
 *   0x082633ca  cmp r5, #0
 *   0x082633cc  bne.w #0x8263564
 *   0x082633d0  ldr r0, [pc, #0x19c]
 *   0x082633d2  b #0x826355e
 *   0x082633d4  strb.w r0, [sp, #0x4f]
 *   0x082633d8  b #0x8263356
 *   0x082633da  mla r0, sl, r4, sb
 *   0x082633de  bl #0x8205384
 *   0x082633e2  cbz r0, #0x826340c
 *   0x082633e4  ldrb.w r3, [r0, #0x64]
 *   0x082633e8  cmp r3, #0xff
 *   0x082633ea  beq #0x826340c
 *   0x082633ec  add.w r1, r0, #0x64
 *   0x082633f0  movs r2, #7
 *   0x082633f2  add.w r0, sp, #0x56
 *   0x082633f6  strb.w fp, [sp, #0x55]
 *   0x082633fa  bl #0x8309de0
 *   0x082633fe  ldrb.w r3, [sp, #0x56]
 *   0x08263402  cmp r3, #1
 *   0x08263404  itt hi
 *   0x08263406  subs r3, #2
 *   0x08263408  strb.w r3, [sp, #0x56]
 *   0x0826340c  adds r4, #1
 *   0x0826340e  ldrb.w r3, [sp, #0x4f]
 *   0x08263412  cmp r3, r4
 *   0x08263414  bgt #0x82633da
 *   0x08263416  b #0x826337a
 *   0x08263418  mov.w sl, #6
 *   0x0826341c  mov.w fp, #3
 *   0x08263420  b #0x826340e
 *   0x08263422  mov r0, sb
 *   0x08263424  bl #0x8309e90
 *   0x08263428  b #0x8263380
 *   0x0826342a  cmp r5, #0
 *   0x0826342c  bne #0x82633d0
 *   0x0826342e  add r2, sp, #0x60
 *   0x08263430  movs r1, #6
 *   0x08263432  bl #0x82630ac
 *   0x08263436  cmp r0, #0
 *   0x08263438  bne.w #0x826355e
 *   0x0826343c  add r6, sp, #0x60
 *   0x0826343e  movs r4, #8
 *   0x08263440  ldr r0, [pc, #0x130]
 *   0x08263442  strh.w r8, [sp, #0x50]
 *   0x08263446  strh.w r7, [sp, #0x52]
 *   0x0826344a  bl #0x81cb184
 *   0x0826344e  uxtb r5, r0
 *   0x08263450  cmp r5, #0x1d
 *   0x08263452  bhi #0x8263470
 *   0x08263454  adds r3, r5, #1
 *   0x08263456  strb.w r3, [sp, #0xa1]
 *   0x0826345a  mov r2, r5
 *   0x0826345c  movs r3, #9
 *   0x0826345e  ldr r1, [pc, #0x114]
 *   0x08263460  strb.w r3, [sp, #0xa2]
 *   0x08263464  add.w r0, sp, #0xa3
 *   0x08263468  bl #0x8309de0
 *   0x0826346c  adds r5, #2
 *   0x0826346e  uxtb r5, r5
 *   0x08263470  cmp r4, #0x1a
 *   0x08263472  bhi #0x826349e
 *   0x08263474  movs r3, #2
 *   0x08263476  strb.w r3, [sp, #0x81]
 *   0x0826347a  movw r3, #0x601
 *   0x0826347e  strh.w r3, [sp, #0x82]
 *   0x08263482  adds r3, r4, #1
 *   0x08263484  strb.w r3, [sp, #0x84]
 *   0x08263488  mov r2, r4
 *   0x0826348a  movs r3, #0xff
 *   0x0826348c  mov r1, r6
 *   0x0826348e  add.w r0, sp, #0x86
 *   0x08263492  strb.w r3, [sp, #0x85]
 *   0x08263496  bl #0x8309de0
 *   0x0826349a  adds r5, r4, #5
 *   0x0826349c  uxtb r5, r5
 *   0x0826349e  cmp r5, #0xd
 *   0x082634a0  bhi #0x8263554
 *   0x082634a2  ldr r3, [pc, #0xd4]
 *   0x082634a4  add r2, sp, #0x70
 *   0x082634a6  add.w r6, r3, #0x10
 *   0x082634aa  mov r7, r2
 *   0x082634ac  ldr r0, [r3]
 *   0x082634ae  ldr r1, [r3, #4]
 *   0x082634b0  mov r4, r2
 *   0x082634b2  stm r4!, {r0, r1}
 *   0x082634b4  adds r3, #8
 *   0x082634b6  cmp r3, r6
 *   0x082634b8  mov r2, r4
 *   0x082634ba  bne #0x82634ac
 *   0x082634bc  add r3, sp, #0xc0
 *   0x082634be  adds r4, r3, r5
 *   0x082634c0  movs r3, #0x11
 *   0x082634c2  strb r3, [r4, #-0x3f]
 *   0x082634c6  adds r6, r5, #1
 *   0x082634c8  add r3, sp, #0xc0
 *   0x082634ca  add r6, r3
 *   0x082634cc  movs r3, #7
 *   0x082634ce  strb r3, [r6, #-0x3f]
 *   0x082634d2  adds r0, r5, #3
 *   0x082634d4  add r3, sp, #0x80
 *   0x082634d6  movs r2, #0x10
 *   0x082634d8  mov r1, r7
 *   0x082634da  add r0, r3
 *   0x082634dc  bl #0x8309de0
 *   0x082634e0  ldrb r3, [r4, #-0x2e]
 *   0x082634e4  str r3, [sp, #0x40]
 *   0x082634e6  ldrb r3, [r4, #-0x2f]
 *   0x082634ea  str r3, [sp, #0x3c]
 *   0x082634ec  ldrb r3, [r4, #-0x30]
 *   0x082634f0  str r3, [sp, #0x38]
 *   0x082634f2  ldrb r3, [r4, #-0x31]
 *   0x082634f6  str r3, [sp, #0x34]
 *   0x082634f8  ldrb r3, [r4, #-0x32]
 *   0x082634fc  str r3, [sp, #0x30]
 *   0x082634fe  ldrb r3, [r4, #-0x33]
 *   0x08263502  str r3, [sp, #0x2c]
 *   0x08263504  ldrb r3, [r4, #-0x34]
 *   0x08263508  str r3, [sp, #0x28]
 *   0x0826350a  ldrb r3, [r4, #-0x35]
 *   0x0826350e  str r3, [sp, #0x24]
 *   0x08263510  ldrb r3, [r4, #-0x36]
 *   0x08263514  str r3, [sp, #0x20]
 *   0x08263516  ldrb r3, [r4, #-0x37]
 *   0x0826351a  str r3, [sp, #0x1c]
 *   0x0826351c  ldrb r3, [r4, #-0x38]
 *   0x08263520  str r3, [sp, #0x18]
 *   0x08263522  ldrb r3, [r4, #-0x39]
 *   0x08263526  str r3, [sp, #0x14]
 *   0x08263528  ldrb r3, [r4, #-0x3a]
 *   0x0826352c  str r3, [sp, #0x10]
 *   0x0826352e  ldrb r3, [r4, #-0x3b]
 *   0x08263532  str r3, [sp, #0xc]
 *   0x08263534  ldrb r3, [r4, #-0x3c]
 *   0x08263538  str r3, [sp, #8]
 *   0x0826353a  ldrb r3, [r4, #-0x3d]
 *   0x0826353e  str r3, [sp, #4]
 *   0x08263540  ldrb r3, [r6, #-0x3f]
 *   0x08263544  str r3, [sp]
 *   0x08263546  ldrb r3, [r4, #-0x3f]
 *   0x0826354a  ldr r1, [pc, #0x30]
 *   0x0826354c  ldr r0, [pc, #0x30]
 *   0x0826354e  movs r2, #0x12
 *   0x08263550  bl #0x8309260
 *   0x08263554  add r2, sp, #0xa0
 *   0x08263556  add r1, sp, #0x80
 *   0x08263558  add r0, sp, #0x50
 *   0x0826355a  bl #0x82632b0
 *   0x0826355e  add sp, #0xc4
 *   0x08263560  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08263564  cmp r5, #8
 *   0x08263566  mov r4, r5
 *   0x08263568  it lo
 *   0x0826356a  movs r4, #8
 *   0x0826356c  b #0x8263440
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08205384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08205bac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08205c14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082630ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082632b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08263328(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08263328;
L08263328:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    r6 = r2;
    r5 = r3;
    r8 = r0;
    r0 = ext_08205bac(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 871)) = (uint8_t)r0;
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08309830(r0, r1, r2, r3);
    r9 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082633d4;
L0826334e:
    r1 = (uint32_t)(uintptr_t)(_frame + 792) + 0x0000004Fu;
    r0 = ext_08205c14(r0, r1, r2, r3);
L08263356:
    r3 = 0x05000500u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 876)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 876)) + 4) = r4;
    *(volatile uint8_t *)((_frame + 877)) = (uint8_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 883)) = (uint32_t)r4;
    *(volatile uint8_t *)((_frame + 885)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 871));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263418;
L0826337a:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263422;
L08263380:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000080u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r4 = 0x0000001Fu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 792) + 0x000000A0u;
    *(volatile uint8_t *)((_frame + 920)) = (uint8_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r4;
    r0 = ext_0821e998(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 888)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 888)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 896)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 896)) + 4) = r3;
    r3 = r8 - 0x00000020u;
    r3 = r3 & 0xFFFFu;
    r2 = 0x3FE0u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082633d0;
L082633ba:
    r3 = r7 - 0x00000020u;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082633d0;
L082633c4:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082633d0;
L082633c8:
    if (r6 == 0) goto L0826342a;
L082633ca:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263564;
L082633d0:
    r0 = 0x03FFFFF1u;
    goto L0826355e;
L082633d4:
    *(volatile uint8_t *)((_frame + 871)) = (uint8_t)r0;
    goto L08263356;
L082633da:
    r0 = r10 * r4 + r9;
    r0 = ext_08205384(r0, r1, r2, r3);
    if (r0 == 0) goto L0826340c;
L082633e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 100));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826340c;
L082633ec:
    r1 = r0 + 0x00000064u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000056u;
    *(volatile uint8_t *)((_frame + 877)) = (uint8_t)r11;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 878));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 - 0x00000002u;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)((_frame + 878)) = (uint8_t)r3;
    }
L0826340c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L0826340e:
    r3 = *(volatile uint8_t *)((_frame + 871));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082633da;
L08263416:
    goto L0826337a;
L08263418:
    r10 = 0x00000006u;
    r11 = 0x00000003u;
    goto L0826340e;
L08263422:
    r0 = r9;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08263380;
L0826342a:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082633d0;
L0826342e:
    r2 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000060u;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082630ac(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826355e;
L0826343c:
    r6 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000060u;
    r4 = 0x00000008u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08263440:
    r0 = 0x142404D2u;
    *(volatile uint16_t *)((_frame + 872)) = (uint16_t)r8;
    *(volatile uint16_t *)((_frame + 874)) = (uint16_t)r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r5 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08263470;
L08263454:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 953)) = (uint8_t)r3;
    r2 = r5;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x142404D2u;
    *(volatile uint8_t *)((_frame + 954)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 792) + 0x000000A3u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
L08263470:
    { int64_t _d = (int64_t)(r4) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0826349e;
L08263474:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 921)) = (uint8_t)r3;
    r3 = 0x0601u;
    *(volatile uint16_t *)((_frame + 922)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 924)) = (uint8_t)r3;
    r2 = r4;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000086u;
    *(volatile uint8_t *)((_frame + 925)) = (uint8_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
L0826349e:
    { int64_t _d = (int64_t)(r5) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08263554;
L082634a2:
    r3 = 0x0832917Eu;
    r2 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000070u;
    r6 = r3 + 0x00000010u;
    r7 = r2;
L082634ac:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r4 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    if (!fZ) goto L082634ac;
L082634bc:
    r3 = (uint32_t)(uintptr_t)(_frame + 792) + 0x000000C0u;
    { uint64_t _s = (uint64_t)(r3) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -63)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 792) + 0x000000C0u;
    r6 = r6 + r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -63)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000080u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r0 + r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -46));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -47));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -48));
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -49));
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -50));
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -51));
    *(volatile uint32_t *)((_frame + 836)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -52));
    *(volatile uint32_t *)((_frame + 832)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -53));
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -54));
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -55));
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -56));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -57));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -58));
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -59));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -60));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -61));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -63));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -63));
    r1 = 0x060BFE99u;
    r0 = 0x08338C18u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08263554:
    r2 = (uint32_t)(uintptr_t)(_frame + 792) + 0x000000A0u;
    r1 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000080u;
    r0 = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000050u;
    r0 = ext_082632b0(r0, r1, r2, r3);
L0826355e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08263564:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r4 = 0x00000008u;
    }
    goto L08263440;
    return r0;
}
