/*
 * func_082822e4 — S865 CM4 image, flash 0x082822E4, 414 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082822e4  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082822e8  ldr r2, [pc, #0x198]
 *   0x082822ea  cmp r0, #2
 *   0x082822ec  ldr r3, [r2]
 *   0x082822ee  mov r5, r0
 *   0x082822f0  it ne
 *   0x082822f2  adds r7, r0, #5
 *   0x082822f4  mov sl, r2
 *   0x082822f6  iteet ne
 *   0x082822f8  add.w r0, r3, r0, lsl #2
 *   0x082822fc  ldrd r2, r8, [r3, #0x28]
 *   0x08282300  add.w r7, r3, #0x30
 *   0x08282304  add.w r7, r3, r7, lsl #2
 *   0x08282308  add r3, r5
 *   0x0828230a  it ne
 *   0x0828230c  ldr r2, [r0, #4]
 *   0x0828230e  ldrb.w r3, [r3, #0x170]
 *   0x08282312  it ne
 *   0x08282314  ldr.w r8, [r0, #0xc]
 *   0x08282318  cbz r3, #0x8282330
 *   0x0828231a  cbnz r5, #0x828232a
 *   0x0828231c  ldr r1, [pc, #0x168]
 *   0x0828231e  mov r2, r5
 *   0x08282320  ldr r0, [pc, #0x168]
 *   0x08282322  bl #0x81fc2b8
 *   0x08282326  movs r0, #0
 *   0x08282328  b #0x8282468
 *   0x0828232a  ldr r1, [pc, #0x164]
 *   0x0828232c  movs r2, #0
 *   0x0828232e  b #0x8282320
 *   0x08282330  ldr.w fp, [pc, #0x178]
 *   0x08282334  ldr r4, [pc, #0x15c]
 *   0x08282336  ldrb.w r3, [fp]
 *   0x0828233a  ldr.w r6, [r4, r5, lsl #2]
 *   0x0828233e  str r2, [sp, #4]
 *   0x08282340  adds r3, #3
 *   0x08282342  add r1, r3
 *   0x08282344  add r6, r1
 *   0x08282346  bic r6, r6, #3
 *   0x0828234a  bl #0x829688c
 *   0x0828234e  mov r1, r6
 *   0x08282350  mov r0, r5
 *   0x08282352  bl #0x82821ec
 *   0x08282356  mov sb, r4
 *   0x08282358  cbnz r0, #0x8282360
 *   0x0828235a  ldr r4, [r7]
 *   0x0828235c  ldr r2, [sp, #4]
 *   0x0828235e  cbnz r4, #0x8282396
 *   0x08282360  bl #0x82968cc
 *   0x08282364  cbnz r5, #0x8282374
 *   0x08282366  ldr r1, [pc, #0x130]
 *   0x08282368  ldr r0, [pc, #0x120]
 *   0x0828236a  mov r3, r6
 *   0x0828236c  movs r2, #1
 *   0x0828236e  bl #0x81fc2b8
 *   0x08282372  b #0x8282326
 *   0x08282374  cmp r5, #1
 *   0x08282376  bne #0x8282326
 *   0x08282378  mov r3, r6
 *   0x0828237a  ldr r6, [pc, #0x120]
 *   0x0828237c  ldr r1, [pc, #0x120]
 *   0x0828237e  ldr r0, [pc, #0x10c]
 *   0x08282380  mov r2, r5
 *   0x08282382  bl #0x81fc2b8
 *   0x08282386  ldrb r4, [r6]
 *   0x08282388  cmp r4, #0
 *   0x0828238a  bne #0x8282326
 *   0x0828238c  mov r0, r5
 *   0x0828238e  bl #0x8282288
 *   0x08282392  strb r5, [r6]
 *   0x08282394  b #0x8282326
 *   0x08282396  ldr r3, [r4]
 *   0x08282398  bic r3, r3, #0xc0000000
 *   0x0828239c  add r3, r4
 *   0x0828239e  add r2, r8
 *   0x082823a0  cmp r3, r2
 *   0x082823a2  bls #0x82823b2
 *   0x082823a4  ldr r2, [pc, #0xfc]
 *   0x082823a6  movw r3, #0x1e5
 *   0x082823aa  add.w r1, r2, #0x45
 *   0x082823ae  bl #0x81fc7fc
 *   0x082823b2  ldrb.w r2, [fp]
 *   0x082823b6  ldr r3, [r4]
 *   0x082823b8  ldr.w r0, [sb, r5, lsl #2]
 *   0x082823bc  bic r3, r3, #0xc0000000
 *   0x082823c0  add.w ip, r2, #4
 *   0x082823c4  subs r3, r3, r6
 *   0x082823c6  add r0, ip
 *   0x082823c8  cmp r3, r0
 *   0x082823ca  rsb.w r1, r2, #4
 *   0x082823ce  blo #0x828246e
 *   0x082823d0  adds r0, r6, #4
 *   0x082823d2  adds r3, r4, r0
 *   0x082823d4  str r3, [r7]
 *   0x082823d6  ldr r3, [r4]
 *   0x082823d8  bic r3, r3, #0xc0000000
 *   0x082823dc  subs r3, r3, r6
 *   0x082823de  subs r3, #4
 *   0x082823e0  cmp r2, #4
 *   0x082823e2  str r3, [r4, r0]
 *   0x082823e4  bne #0x82823fe
 *   0x082823e6  ldr r0, [r7]
 *   0x082823e8  ldr r7, [r0]
 *   0x082823ea  bic r3, r7, #0xc0000000
 *   0x082823ee  add r3, r1
 *   0x082823f0  add.w ip, r0, r3
 *   0x082823f4  strh r7, [r0, r3]
 *   0x082823f6  ldr r3, [pc, #0xb0]
 *   0x082823f8  ldr r3, [r3]
 *   0x082823fa  strh.w r3, [ip, #2]
 *   0x082823fe  ldr r0, [pc, #0x9c]
 *   0x08282400  orr r3, r6, #0x40000000
 *   0x08282404  movs r7, #0
 *   0x08282406  add r1, r6
 *   0x08282408  cmp r2, #4
 *   0x0828240a  strb r7, [r0]
 *   0x0828240c  str r3, [r4]
 *   0x0828240e  add.w r0, r4, r1
 *   0x08282412  bne #0x828247a
 *   0x08282414  strh r3, [r4, r1]
 *   0x08282416  ldr r3, [pc, #0x90]
 *   0x08282418  ldr r3, [r3]
 *   0x0828241a  strh r3, [r0, #2]
 *   0x0828241c  bl #0x82968cc
 *   0x08282420  ldr.w r3, [sl]
 *   0x08282424  add.w r1, r3, r5, lsl #2
 *   0x08282428  lsls r7, r5, #2
 *   0x0828242a  ldr r2, [r1, #0x40]
 *   0x0828242c  adds r2, #1
 *   0x0828242e  str r2, [r1, #0x40]
 *   0x08282430  cbnz r5, #0x8282440
 *   0x08282432  ldr r2, [r1, #0x34]
 *   0x08282434  ldr r0, [r4]
 *   0x08282436  subs r2, #4
 *   0x08282438  bic r0, r0, #0xc0000000
 *   0x0828243c  subs r2, r2, r0
 *   0x0828243e  str r2, [r1, #0x34]
 *   0x08282440  add r3, r7
 *   0x08282442  ldr r2, [r3, #0x34]
 *   0x08282444  ldr r1, [r3, #0x4c]
 *   0x08282446  sub.w r2, r8, r2
 *   0x0828244a  cmp r2, r1
 *   0x0828244c  it hi
 *   0x0828244e  str r2, [r3, #0x4c]
 *   0x08282450  cbnz r5, #0x8282460
 *   0x08282452  ldrb.w r2, [fp]
 *   0x08282456  mov r1, r5
 *   0x08282458  subs r2, r6, r2
 *   0x0828245a  adds r0, r4, #4
 *   0x0828245c  bl #0x828380c
 *   0x08282460  ldr.w r0, [sb, r5, lsl #2]
 *   0x08282464  adds r0, #4
 *   0x08282466  add r0, r4
 *   0x08282468  add sp, #0xc
 *   0x0828246a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0828246e  movs r3, #0
 *   0x08282470  str r3, [r7]
 *   0x08282472  ldr r6, [r4]
 *   0x08282474  bic r6, r6, #0xc0000000
 *   0x08282478  b #0x82823fe
 *   0x0828247a  ldr r1, [pc, #0x2c]
 *   0x0828247c  bl #0x8283798
 *   0x08282480  b #0x828241c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082821ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082822e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082822e4;
L082822e4:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x142416FCu;
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r5 = r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = r0 + 0x00000005u;
    }
    r10 = r2;
    /* iteet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r3 + sh_lsl(r0, 2u);
    }
    if (fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
        r8 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 40)) + 4);
    }
    if (fZ) {
        r7 = r3 + 0x00000030u;
    }
    if (!fZ) {
        r7 = r3 + sh_lsl(r7, 2u);
    }
    r3 = r3 + r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    }
    if (r3 == 0) goto L08282330;
L0828231a:
    if (r5 != 0) goto L0828232a;
L0828231c:
    r1 = 0x06029A9Bu;
    r2 = r5;
L08282320:
    r0 = 0x0830F7ACu;
    r0 = ext_081fc2b8(r0, r1, r2, r3);
L08282326:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08282468;
L0828232a:
    r1 = 0x06029A64u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08282320;
L08282330:
    r11 = 0x142416F8u;
    r4 = 0x142418A8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r5 << 2)));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r1 + r3;
    r6 = r6 + r1;
    r6 = (r6 & ~0x00000003u);
    r0 = ext_0829688c(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    r0 = ext_082821ec(r0, r1, r2, r3);
    r9 = r4;
    if (r0 != 0) goto L08282360;
L0828235a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)((_frame + 980));
    if (r4 != 0) goto L08282396;
L08282360:
    r0 = ext_082968cc(r0, r1, r2, r3);
    if (r5 != 0) goto L08282374;
L08282366:
    r1 = 0x0602998Cu;
    r0 = 0x0830F7ACu;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2b8(r0, r1, r2, r3);
    goto L08282326;
L08282374:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282326;
L08282378:
    r3 = r6;
    r6 = 0x142418B9u;
    r1 = 0x0602993Eu;
    r0 = 0x0830F7ACu;
    r2 = r5;
    r0 = ext_081fc2b8(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282326;
L0828238c:
    r0 = r5;
    r0 = ext_08282288(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r5;
    goto L08282326;
L08282396:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0xC0000000u);
    r3 = r3 + r4;
    r2 = r2 + r8;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082823b2;
L082823a4:
    r2 = 0x060DEF3Bu;
    r3 = 0x01E5u;
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082823b2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r5 << 2)));
    r3 = (r3 & ~0xC0000000u);
    r12 = r2 + 0x00000004u;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 + r12;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u - r2;
    if (!fC) goto L0828246e;
L082823d0:
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint32_t)r3;
    if (!fZ) goto L082823fe;
L082823e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = (r7 & ~0xC0000000u);
    r3 = r3 + r1;
    r12 = r0 + r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r3)) = (uint16_t)r7;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 2)) = (uint16_t)r3;
L082823fe:
    r0 = 0x142418B9u;
    r3 = (r6 | 0x40000000u);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r6;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = r4 + r1;
    if (!fZ) goto L0828247a;
L08282414:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r1)) = (uint16_t)r3;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint16_t)r3;
L0828241c:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = r3 + sh_lsl(r5, 2u);
    r7 = sh_lsl(r5, 0x00000002u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64)) = (uint32_t)r2;
    if (r5 != 0) goto L08282440;
L08282432:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = (r0 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52)) = (uint32_t)r2;
L08282440:
    r3 = r3 + r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76));
    r2 = r8 - r2;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r2;
    }
    if (r5 != 0) goto L08282460;
L08282452:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r1 = r5;
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0828380c(r0, r1, r2, r3);
L08282460:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r5 << 2)));
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r4;
L08282468:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828246e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r6 = (r6 & ~0xC0000000u);
    goto L082823fe;
L0828247a:
    r1 = 0x142416F4u;
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L0828241c;
    return r0;
}
