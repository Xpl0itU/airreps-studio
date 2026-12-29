/*
 * fn_082350fc — S865 CM4 image, flash 0x082350FC, 696 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082350fc  push {r4, r5, r6, r7, lr}
 *   0x082350fe  sub sp, #0x1c
 *   0x08235100  mov r6, r0
 *   0x08235102  movs r5, #0
 *   0x08235104  mov.w r0, #0x408
 *   0x08235108  str r5, [sp, #4]
 *   0x0823510a  bl #0x8309830
 *   0x0823510e  mov r4, r0
 *   0x08235110  cbnz r0, #0x8235124
 *   0x08235112  mov r2, r0
 *   0x08235114  ldr r1, [pc, #0x29c]
 *   0x08235116  ldr r0, [pc, #0x2a0]
 *   0x08235118  bl #0x8309e10
 *   0x0823511c  mov.w r0, #-1
 *   0x08235120  add sp, #0x1c
 *   0x08235122  pop {r4, r5, r6, r7, pc}
 *   0x08235124  mov r1, r5
 *   0x08235126  mov.w r2, #0x408
 *   0x0823512a  bl #0x82665c0
 *   0x0823512e  ldr r7, [r6]
 *   0x08235130  mov r0, r7
 *   0x08235132  bl #0x81cb184
 *   0x08235136  ldr.w ip, [pc, #0x2e0]
 *   0x0823513a  uxth r0, r0
 *   0x0823513c  mov r1, r5
 *   0x0823513e  uxth r3, r1
 *   0x08235140  cmp r3, r0
 *   0x08235142  bls #0x8235198
 *   0x08235144  movs r3, #0
 *   0x08235146  str.w r3, [r4, #0x404]
 *   0x0823514a  ldrb r3, [r6, #0x10]
 *   0x0823514c  cmp r3, #2
 *   0x0823514e  beq #0x82351b0
 *   0x08235150  cmp r3, #3
 *   0x08235152  bne.w #0x82353a6
 *   0x08235156  ldr r3, [pc, #0x264]
 *   0x08235158  ldr r2, [pc, #0x264]
 *   0x0823515a  mov.w r1, #0x400
 *   0x0823515e  mov r0, r4
 *   0x08235160  bl #0x83062e0
 *   0x08235164  ldr r2, [pc, #0x25c]
 *   0x08235166  rsb.w r1, r0, #0x400
 *   0x0823516a  mov r5, r0
 *   0x0823516c  adds r0, r4, r0
 *   0x0823516e  bl #0x83062e0
 *   0x08235172  add r0, r5
 *   0x08235174  rsb.w r1, r0, #0x400
 *   0x08235178  ldr r2, [pc, #0x24c]
 *   0x0823517a  add r0, r4
 *   0x0823517c  bl #0x83062e0
 *   0x08235180  mov r0, r4
 *   0x08235182  bl #0x81cb184
 *   0x08235186  ldr.w r3, [r4, #0x404]
 *   0x0823518a  strh.w r0, [r4, #0x400]
 *   0x0823518e  orr r3, r3, #0x40
 *   0x08235192  str.w r3, [r4, #0x404]
 *   0x08235196  b #0x8235396
 *   0x08235198  uxth r5, r1
 *   0x0823519a  adds r1, #1
 *   0x0823519c  ldrb r3, [r7, r5]
 *   0x0823519e  ldrb.w r2, [r3, ip]
 *   0x082351a2  and r2, r2, #3
 *   0x082351a6  cmp r2, #1
 *   0x082351a8  it eq
 *   0x082351aa  adds r3, #0x20
 *   0x082351ac  strb r3, [r7, r5]
 *   0x082351ae  b #0x823513e
 *   0x082351b0  ldr r3, [r6, #0xc]
 *   0x082351b2  ldr r0, [r6]
 *   0x082351b4  ldr r1, [pc, #0x214]
 *   0x082351b6  add r2, sp, #4
 *   0x082351b8  add r0, r3
 *   0x082351ba  bl #0x8306578
 *   0x082351be  mov r5, r0
 *   0x082351c0  ldr r0, [pc, #0x20c]
 *   0x082351c2  bl #0x81cb184
 *   0x082351c6  ldr r1, [pc, #0x208]
 *   0x082351c8  mov r2, r0
 *   0x082351ca  mov r0, r5
 *   0x082351cc  bl #0x8306434
 *   0x082351d0  mov r2, r0
 *   0x082351d2  cmp r0, #0
 *   0x082351d4  bne #0x8235272
 *   0x082351d6  movs r3, #3
 *   0x082351d8  ldr r1, [pc, #0x1f8]
 *   0x082351da  ldr r0, [pc, #0x1dc]
 *   0x082351dc  str r3, [sp, #0xc]
 *   0x082351de  bl #0x830a300
 *   0x082351e2  ldr r0, [pc, #0x1f4]
 *   0x082351e4  ldr r6, [pc, #0x1f4]
 *   0x082351e6  bl #0x81cb184
 *   0x082351ea  ldr r1, [pc, #0x1ec]
 *   0x082351ec  mov r2, r0
 *   0x082351ee  mov r0, r5
 *   0x082351f0  bl #0x8306434
 *   0x082351f4  cbnz r0, #0x8235256
 *   0x082351f6  movw r3, #0xaaff
 *   0x082351fa  str r3, [r6]
 *   0x082351fc  movs r3, #1
 *   0x082351fe  strb.w r3, [sp, #0x10]
 *   0x08235202  add r0, sp, #0x10
 *   0x08235204  movs r3, #0x1e
 *   0x08235206  str r3, [sp, #0x14]
 *   0x08235208  bl #0x81cfc1c
 *   0x0823520c  ldr r0, [pc, #0x1d0]
 *   0x0823520e  add r1, sp, #8
 *   0x08235210  bl #0x8309870
 *   0x08235214  cbz r0, #0x8235222
 *   0x08235216  ldr r1, [pc, #0x1cc]
 *   0x08235218  movs r2, #0xdd
 *   0x0823521a  add.w r0, r1, #0x48
 *   0x0823521e  bl #0x8267e20
 *   0x08235222  ldr r0, [pc, #0x1c4]
 *   0x08235224  bl #0x81cfb38
 *   0x08235228  ldr r2, [pc, #0x1c0]
 *   0x0823522a  mov r3, r5
 *   0x0823522c  mov.w r1, #0x400
 *   0x08235230  mov r0, r4
 *   0x08235232  bl #0x83062e0
 *   0x08235236  mov r0, r4
 *   0x08235238  bl #0x81cb184
 *   0x0823523c  movs r3, #0x10
 *   0x0823523e  strh.w r0, [r4, #0x400]
 *   0x08235242  str.w r3, [r4, #0x404]
 *   0x08235246  mov r0, r4
 *   0x08235248  bl #0x822b1f4
 *   0x0823524c  movs r3, #0
 *   0x0823524e  strh.w r3, [r4, #0x400]
 *   0x08235252  movs r3, #0x40
 *   0x08235254  b #0x8235192
 *   0x08235256  ldr r0, [pc, #0x198]
 *   0x08235258  bl #0x81cb184
 *   0x0823525c  ldr r1, [pc, #0x190]
 *   0x0823525e  mov r2, r0
 *   0x08235260  mov r0, r5
 *   0x08235262  bl #0x8306434
 *   0x08235266  cbnz r0, #0x823526e
 *   0x08235268  movw r3, #0xbbff
 *   0x0823526c  b #0x82351fa
 *   0x0823526e  movs r3, #0xff
 *   0x08235270  b #0x82351fa
 *   0x08235272  ldr r0, [pc, #0x180]
 *   0x08235274  bl #0x81cb184
 *   0x08235278  ldr r1, [pc, #0x178]
 *   0x0823527a  mov r2, r0
 *   0x0823527c  mov r0, r5
 *   0x0823527e  bl #0x8306434
 *   0x08235282  mov r7, r0
 *   0x08235284  cbnz r0, #0x82352a0
 *   0x08235286  ldr r3, [pc, #0x154]
 *   0x08235288  str r0, [r3]
 *   0x0823528a  ldr r0, [pc, #0x16c]
 *   0x0823528c  bl #0x81cfb14
 *   0x08235290  ldr r1, [pc, #0x168]
 *   0x08235292  ldr r0, [pc, #0x124]
 *   0x08235294  mov r2, r7
 *   0x08235296  bl #0x830a300
 *   0x0823529a  strh.w r7, [r4, #0x400]
 *   0x0823529e  b #0x8235252
 *   0x082352a0  ldr r0, [pc, #0x15c]
 *   0x082352a2  bl #0x81cb184
 *   0x082352a6  ldr r1, [pc, #0x158]
 *   0x082352a8  mov r2, r0
 *   0x082352aa  mov r0, r5
 *   0x082352ac  bl #0x8306434
 *   0x082352b0  mov r7, r0
 *   0x082352b2  cbnz r0, #0x82352da
 *   0x082352b4  ldr r1, [pc, #0x14c]
 *   0x082352b6  ldr r0, [r6]
 *   0x082352b8  bl #0x83064d4
 *   0x082352bc  ldr r1, [pc, #0x144]
 *   0x082352be  mov r0, r7
 *   0x082352c0  bl #0x83064d4
 *   0x082352c4  bl #0x8305484
 *   0x082352c8  movw r3, #0xa1ff
 *   0x082352cc  orr.w r0, r3, r0, lsl #16
 *   0x082352d0  ldr r3, [pc, #0x108]
 *   0x082352d2  str r0, [r3]
 *   0x082352d4  bl #0x82350c4
 *   0x082352d8  b #0x823529a
 *   0x082352da  ldr r0, [pc, #0x12c]
 *   0x082352dc  bl #0x81cb184
 *   0x082352e0  ldr r1, [pc, #0x124]
 *   0x082352e2  mov r2, r0
 *   0x082352e4  mov r0, r5
 *   0x082352e6  bl #0x8306434
 *   0x082352ea  mov r7, r0
 *   0x082352ec  cbnz r0, #0x8235308
 *   0x082352ee  ldr r1, [pc, #0x114]
 *   0x082352f0  ldr r0, [r6]
 *   0x082352f2  bl #0x83064d4
 *   0x082352f6  ldr r1, [pc, #0x10c]
 *   0x082352f8  mov r0, r7
 *   0x082352fa  bl #0x83064d4
 *   0x082352fe  bl #0x8305484
 *   0x08235302  movw r3, #0xa2ff
 *   0x08235306  b #0x82352cc
 *   0x08235308  ldr r0, [pc, #0x100]
 *   0x0823530a  bl #0x81cb184
 *   0x0823530e  ldr r1, [pc, #0xfc]
 *   0x08235310  mov r2, r0
 *   0x08235312  mov r0, r5
 *   0x08235314  bl #0x8306434
 *   0x08235318  mov r7, r0
 *   0x0823531a  cbnz r0, #0x8235336
 *   0x0823531c  ldr r1, [pc, #0xe4]
 *   0x0823531e  ldr r0, [r6]
 *   0x08235320  bl #0x83064d4
 *   0x08235324  ldr r1, [pc, #0xdc]
 *   0x08235326  mov r0, r7
 *   0x08235328  bl #0x83064d4
 *   0x0823532c  bl #0x8305484
 *   0x08235330  movw r3, #0xa3ff
 *   0x08235334  b #0x82352cc
 *   0x08235336  ldr r0, [pc, #0xd8]
 *   0x08235338  bl #0x81cb184
 *   0x0823533c  ldr r1, [pc, #0xd0]
 *   0x0823533e  mov r2, r0
 *   0x08235340  mov r0, r5
 *   0x08235342  bl #0x8306434
 *   0x08235346  mov r5, r0
 *   0x08235348  cbnz r0, #0x8235374
 *   0x0823534a  ldr r1, [pc, #0xb8]
 *   0x0823534c  ldr r0, [r6]
 *   0x0823534e  bl #0x83064d4
 *   0x08235352  ldr r1, [pc, #0xb0]
 *   0x08235354  mov r0, r5
 *   0x08235356  bl #0x83064d4
 *   0x0823535a  bl #0x8305484
 *   0x0823535e  movw r3, #0xa4ff
 *   0x08235362  orr.w r0, r3, r0, lsl #16
 *   0x08235366  ldr r3, [pc, #0x74]
 *   0x08235368  str r0, [r3]
 *   0x0823536a  bl #0x82350c4
 *   0x0823536e  strh.w r5, [r4, #0x400]
 *   0x08235372  b #0x8235252
 *   0x08235374  ldr r1, [pc, #0x9c]
 *   0x08235376  mov.w r2, #0x400
 *   0x0823537a  mov r0, r4
 *   0x0823537c  bl #0x8306458
 *   0x08235380  mov r0, r4
 *   0x08235382  bl #0x81cb184
 *   0x08235386  movs r3, #0x80
 *   0x08235388  strh.w r0, [r4, #0x400]
 *   0x0823538c  str.w r3, [r4, #0x404]
 *   0x08235390  mov r0, r4
 *   0x08235392  bl #0x822b1f4
 *   0x08235396  mov r0, r4
 *   0x08235398  bl #0x822b1f4
 *   0x0823539c  mov r0, r4
 *   0x0823539e  bl #0x8309e90
 *   0x082353a2  movs r0, #0
 *   0x082353a4  b #0x8235120
 *   0x082353a6  mov r0, r4
 *   0x082353a8  bl #0x81cb184
 *   0x082353ac  movs r3, #0x80
 *   0x082353ae  strh.w r0, [r4, #0x400]
 *   0x082353b2  b #0x8235192
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cfb14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cfb38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cfc1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082350c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309870(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082350fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082350fc;
L082350fc:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000408u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r5;
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08235124;
L08235112:
    r2 = r0;
    r1 = 0x060941B2u;
    r0 = 0x08339174u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L08235120:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08235124:
    r1 = r5;
    r2 = 0x00000408u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r12 = 0x08338561u;
    r0 = r0 & 0xFFFFu;
    r1 = r5;
L0823513e:
    r3 = r1 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08235198;
L08235144:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082351b0;
L08235150:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082353a6;
L08235156:
    r3 = 0x0831544Bu;
    r2 = 0x0832D4F3u;
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r2 = 0x08315455u;
    r1 = 0x00000400u - r0;
    r5 = r0;
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r0 + r5;
    r1 = 0x00000400u - r0;
    r2 = 0x08315467u;
    r0 = r0 + r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r3 = (r3 | 0x00000040u);
L08235192:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    goto L08235396;
L08235198:
    r5 = r1 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r5));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r12));
    r2 = (r2 & 0x00000003u);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r5)) = (uint8_t)r3;
    goto L0823513e;
L082351b0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x08312F96u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = r0 + r3;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x0830FD27u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830FD27u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08235272;
L082351d6:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060941F0u;
    r0 = 0x08339174u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = 0x083154CBu;
    r6 = 0x0428FD34u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083154CBu;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L08235256;
L082351f6:
    r3 = 0xAAFFu;
L082351fa:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r3 = 0x0000001Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_081cfc1c(r0, r1, r2, r3);
    r0 = 0x01020003u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = ext_08309870(r0, r1, r2, r3);
    if (r0 == 0) goto L08235222;
L08235216:
    r1 = 0x06094230u;
    r2 = 0x000000DDu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000048u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08235222:
    r0 = 0xCAFE0065u;
    r0 = ext_081cfb38(r0, r1, r2, r3);
    r2 = 0x083154F6u;
    r3 = r5;
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r3;
L08235252:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08235192;
L08235256:
    r0 = 0x083154E0u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083154E0u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L0823526e;
L08235268:
    r3 = 0xBBFFu;
    goto L082351fa;
L0823526e:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082351fa;
L08235272:
    r0 = 0x08314DD9u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08314DD9u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082352a0;
L08235286:
    r3 = 0x0428FD34u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = 0xCAFEBABEu;
    r0 = ext_081cfb14(r0, r1, r2, r3);
    r1 = 0x06094292u;
    r0 = 0x08339174u;
    r2 = r7;
    r0 = ext_0830a300(r0, r1, r2, r3);
L0823529a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r7;
    goto L08235252;
L082352a0:
    r0 = 0x08315501u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08315501u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082352da;
L082352b4:
    r1 = 0x083153CDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_083064d4(r0, r1, r2, r3);
    r1 = 0x083153CDu;
    r0 = r7;
    r0 = ext_083064d4(r0, r1, r2, r3);
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0xA1FFu;
L082352cc:
    r0 = (r3 | sh_lsl(r0, 16u));
    r3 = 0x0428FD34u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = ext_082350c4(r0, r1, r2, r3);
    goto L0823529a;
L082352da:
    r0 = 0x08315513u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08315513u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08235308;
L082352ee:
    r1 = 0x083153CDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_083064d4(r0, r1, r2, r3);
    r1 = 0x083153CDu;
    r0 = r7;
    r0 = ext_083064d4(r0, r1, r2, r3);
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0xA2FFu;
    goto L082352cc;
L08235308:
    r0 = 0x08315525u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08315525u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08235336;
L0823531c:
    r1 = 0x083153CDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_083064d4(r0, r1, r2, r3);
    r1 = 0x083153CDu;
    r0 = r7;
    r0 = ext_083064d4(r0, r1, r2, r3);
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0xA3FFu;
    goto L082352cc;
L08235336:
    r0 = 0x08315538u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08315538u;
    r2 = r0;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08235374;
L0823534a:
    r1 = 0x083153CDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_083064d4(r0, r1, r2, r3);
    r1 = 0x083153CDu;
    r0 = r5;
    r0 = ext_083064d4(r0, r1, r2, r3);
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = 0xA4FFu;
    r0 = (r3 | sh_lsl(r0, 16u));
    r3 = 0x0428FD34u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = ext_082350c4(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r5;
    goto L08235252;
L08235374:
    r1 = 0x0831554Bu;
    r2 = 0x00000400u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
L08235396:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08235120;
L082353a6:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08235192;
    return r0;
}
