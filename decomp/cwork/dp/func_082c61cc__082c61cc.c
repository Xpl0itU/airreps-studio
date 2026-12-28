/*
 * func_082c61cc — S865 CM4 image, flash 0x082C61CC, 686 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c61cc  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082c61d0  ldr r2, [pc, #0x2a8]
 *   0x082c61d2  ldrb r3, [r0]
 *   0x082c61d4  ldr r6, [r2]
 *   0x082c61d6  mov r5, r0
 *   0x082c61d8  add.w r7, r6, #0x2e8
 *   0x082c61dc  mov r8, r2
 *   0x082c61de  cmp r3, #0xe
 *   0x082c61e0  bhi.w #0x82c646c
 *   0x082c61e4  tbh [pc, r3, lsl #1]
 *   0x082c6206  movs r3, #3
 *   0x082c6208  strb.w r3, [r6, #0xd0]
 *   0x082c620c  ldrb r3, [r6, #5]
 *   0x082c620e  clz r3, r3
 *   0x082c6212  lsrs r3, r3, #5
 *   0x082c6214  str r3, [sp]
 *   0x082c6216  mov r1, r0
 *   0x082c6218  movs r3, #0x2d
 *   0x082c621a  movs r2, #1
 *   0x082c621c  mov r0, r7
 *   0x082c621e  bl #0x82d31c8
 *   0x082c6222  ldrb.w r3, [r6, #0x228]
 *   0x082c6226  cbz r3, #0x82c6230
 *   0x082c6228  movs r2, #1
 *   0x082c622a  strb r2, [r5]
 *   0x082c622c  movs r4, #1
 *   0x082c622e  b #0x82c6272
 *   0x082c6230  movs r3, #2
 *   0x082c6232  strb r3, [r5]
 *   0x082c6234  b #0x82c622c
 *   0x082c6236  ldrb.w r4, [r6, #0x228]
 *   0x082c623a  cmp r4, #1
 *   0x082c623c  bne #0x82c6230
 *   0x082c623e  movs r3, #6
 *   0x082c6240  strb.w r3, [r6, #0xd1]
 *   0x082c6244  ldrb r3, [r6, #5]
 *   0x082c6246  clz r3, r3
 *   0x082c624a  lsrs r3, r3, #5
 *   0x082c624c  str r3, [sp]
 *   0x082c624e  mov r1, r0
 *   0x082c6250  movs r3, #0x51
 *   0x082c6252  mov r2, r4
 *   0x082c6254  mov r0, r7
 *   0x082c6256  bl #0x82d31c8
 *   0x082c625a  movs r3, #5
 *   0x082c625c  strb r3, [r5]
 *   0x082c625e  b #0x82c6272
 *   0x082c6260  movs r2, #0
 *   0x082c6262  str r2, [sp]
 *   0x082c6264  movs r3, #2
 *   0x082c6266  movs r1, #0xb
 *   0x082c6268  bl #0x82d3114
 *   0x082c626c  movs r2, #3
 *   0x082c626e  strb r2, [r5]
 *   0x082c6270  movs r4, #3
 *   0x082c6272  mov r0, r4
 *   0x082c6274  add sp, #8
 *   0x082c6276  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082c627a  ldrb r3, [r6, #5]
 *   0x082c627c  clz r3, r3
 *   0x082c6280  lsrs r3, r3, #5
 *   0x082c6282  str r3, [sp]
 *   0x082c6284  mov r1, r0
 *   0x082c6286  movs r3, #0x2e
 *   0x082c6288  movs r2, #1
 *   0x082c628a  mov r0, r7
 *   0x082c628c  bl #0x82d31c8
 *   0x082c6290  movs r3, #4
 *   0x082c6292  b #0x82c6232
 *   0x082c6294  ldrb r3, [r6, #5]
 *   0x082c6296  clz r3, r3
 *   0x082c629a  lsrs r3, r3, #5
 *   0x082c629c  str r3, [sp]
 *   0x082c629e  mov r1, r0
 *   0x082c62a0  movs r3, #7
 *   0x082c62a2  movs r2, #0
 *   0x082c62a4  mov r0, r7
 *   0x082c62a6  bl #0x82d31c8
 *   0x082c62aa  movs r3, #0xe
 *   0x082c62ac  b #0x82c6232
 *   0x082c62ae  ldrb.w r3, [r6, #0xce]
 *   0x082c62b2  cmp r3, #0
 *   0x082c62b4  bne #0x82c62aa
 *   0x082c62b6  movs r1, #0x18
 *   0x082c62b8  movs r0, #0x17
 *   0x082c62ba  bl #0x82abd14
 *   0x082c62be  mov r4, r0
 *   0x082c62c0  cbz r0, #0x82c62f0
 *   0x082c62c2  ldrh.w r8, [r0]
 *   0x082c62c6  movs r2, #6
 *   0x082c62c8  add r8, r0
 *   0x082c62ca  adds r1, r6, r2
 *   0x082c62cc  add.w r0, r8, #2
 *   0x082c62d0  bl #0x8309de0
 *   0x082c62d4  movs r2, #0x10
 *   0x082c62d6  add.w r1, r6, #0xd4
 *   0x082c62da  add.w r0, r8, #8
 *   0x082c62de  bl #0x8309de0
 *   0x082c62e2  ldrb.w r3, [r6, #0xd1]
 *   0x082c62e6  strb.w r3, [r8, #0x18]
 *   0x082c62ea  mov r0, r4
 *   0x082c62ec  bl #0x82abc2c
 *   0x082c62f0  ldrb.w r3, [r6, #0x1d3]
 *   0x082c62f4  cbz r3, #0x82c6320
 *   0x082c62f6  ldrb.w r3, [r6, #0x3a]
 *   0x082c62fa  lsls r2, r3, #0x1d
 *   0x082c62fc  bpl #0x82c6320
 *   0x082c62fe  ldr r3, [pc, #0x180]
 *   0x082c6300  ldrb r3, [r3, #5]
 *   0x082c6302  lsls r3, r3, #0x1d
 *   0x082c6304  bpl #0x82c6320
 *   0x082c6306  ldrb r3, [r6, #5]
 *   0x082c6308  clz r3, r3
 *   0x082c630c  lsrs r3, r3, #5
 *   0x082c630e  str r3, [sp]
 *   0x082c6310  movs r2, #0
 *   0x082c6312  movs r3, #0x43
 *   0x082c6314  mov r1, r5
 *   0x082c6316  mov r0, r7
 *   0x082c6318  bl #0x82d31c8
 *   0x082c631c  movs r3, #6
 *   0x082c631e  b #0x82c6232
 *   0x082c6320  movs r3, #0xc
 *   0x082c6322  strb r3, [r5]
 *   0x082c6324  movs r4, #2
 *   0x082c6326  b #0x82c6272
 *   0x082c6328  ldrb r3, [r6, #5]
 *   0x082c632a  clz r3, r3
 *   0x082c632e  lsrs r3, r3, #5
 *   0x082c6330  str r3, [sp]
 *   0x082c6332  movs r2, #1
 *   0x082c6334  movs r3, #0x37
 *   0x082c6336  mov r1, r0
 *   0x082c6338  mov r0, r7
 *   0x082c633a  bl #0x82d31c8
 *   0x082c633e  movs r2, #1
 *   0x082c6340  strb.w r2, [r6, #0x1e9]
 *   0x082c6344  movs r3, #7
 *   0x082c6346  b #0x82c6232
 *   0x082c6348  ldrb r2, [r6, #5]
 *   0x082c634a  cmp r2, #1
 *   0x082c634c  ittet eq
 *   0x082c634e  movs r3, #0
 *   0x082c6350  str r3, [sp]
 *   0x082c6352  str r2, [sp]
 *   0x082c6354  movs r3, #0x36
 *   0x082c6356  it ne
 *   0x082c6358  movs r3, #0x12
 *   0x082c635a  mov r1, r0
 *   0x082c635c  it ne
 *   0x082c635e  movs r2, #0
 *   0x082c6360  mov r0, r7
 *   0x082c6362  bl #0x82d31c8
 *   0x082c6366  movs r3, #8
 *   0x082c6368  b #0x82c6232
 *   0x082c636a  movs r4, #0
 *   0x082c636c  movs r3, #2
 *   0x082c636e  movs r2, #0x18
 *   0x082c6370  movs r1, #0x7f
 *   0x082c6372  str r4, [sp]
 *   0x082c6374  bl #0x82d3114
 *   0x082c6378  mov r2, r4
 *   0x082c637a  movs r1, #0x11
 *   0x082c637c  mov r0, r5
 *   0x082c637e  bl #0x82d312e
 *   0x082c6382  movs r3, #9
 *   0x082c6384  strb r3, [r5]
 *   0x082c6386  b #0x82c6270
 *   0x082c6388  movs r3, #0
 *   0x082c638a  movs r4, #1
 *   0x082c638c  strb.w r3, [r6, #0x1e9]
 *   0x082c6390  strb.w r4, [r6, #0x227]
 *   0x082c6394  ldrb r6, [r6, #5]
 *   0x082c6396  clz r3, r6
 *   0x082c639a  lsrs r3, r3, #5
 *   0x082c639c  cmp r6, r4
 *   0x082c639e  str r3, [sp]
 *   0x082c63a0  bne #0x82c63b2
 *   0x082c63a2  movs r3, #0x35
 *   0x082c63a4  mov r2, r6
 *   0x082c63a6  mov r1, r5
 *   0x082c63a8  mov r0, r7
 *   0x082c63aa  bl #0x82d31c8
 *   0x082c63ae  movs r3, #0xb
 *   0x082c63b0  b #0x82c6232
 *   0x082c63b2  movs r3, #0x38
 *   0x082c63b4  mov r1, r0
 *   0x082c63b6  mov r2, r4
 *   0x082c63b8  mov r0, r7
 *   0x082c63ba  bl #0x82d31c8
 *   0x082c63be  movs r3, #0xa
 *   0x082c63c0  b #0x82c625c
 *   0x082c63c2  ldrb r3, [r6, #5]
 *   0x082c63c4  str r3, [sp]
 *   0x082c63c6  movs r2, #0
 *   0x082c63c8  movs r3, #0x11
 *   0x082c63ca  b #0x82c63a6
 *   0x082c63cc  ldrb r3, [r6, #5]
 *   0x082c63ce  clz r3, r3
 *   0x082c63d2  lsrs r3, r3, #5
 *   0x082c63d4  str r3, [sp]
 *   0x082c63d6  mov r1, r0
 *   0x082c63d8  movs r3, #0x44
 *   0x082c63da  movs r2, #0
 *   0x082c63dc  mov r0, r7
 *   0x082c63de  bl #0x82d31c8
 *   0x082c63e2  movs r3, #0xc
 *   0x082c63e4  b #0x82c6232
 *   0x082c63e6  ldr.w r3, [r6, #0x2a8]
 *   0x082c63ea  movs r0, #0
 *   0x082c63ec  ldrh r1, [r3]
 *   0x082c63ee  bl #0x82ac00c
 *   0x082c63f2  cmp r0, #0
 *   0x082c63f4  beq #0x82c6324
 *   0x082c63f6  movs r4, #0
 *   0x082c63f8  strb.w r4, [r6, #0x227]
 *   0x082c63fc  bl #0x82abc2c
 *   0x082c6400  ldrb r5, [r6, #5]
 *   0x082c6402  cmp r5, #0
 *   0x082c6404  bne.w #0x82c6272
 *   0x082c6408  ldr.w r0, [r8]
 *   0x082c640c  movs r2, #0xd
 *   0x082c640e  movs r1, #2
 *   0x082c6410  add.w r0, r0, #0x324
 *   0x082c6414  bl #0x82cc2b8
 *   0x082c6418  mov r4, r5
 *   0x082c641a  b #0x82c6272
 *   0x082c641c  ldrb.w r4, [r6, #0xce]
 *   0x082c6420  cbnz r4, #0x82c6462
 *   0x082c6422  movs r1, #0x18
 *   0x082c6424  movs r0, #0x17
 *   0x082c6426  bl #0x82abd14
 *   0x082c642a  mov r5, r0
 *   0x082c642c  cmp r0, #0
 *   0x082c642e  beq.w #0x82c6324
 *   0x082c6432  ldrh r7, [r0]
 *   0x082c6434  movs r2, #6
 *   0x082c6436  add r7, r0
 *   0x082c6438  adds r1, r6, r2
 *   0x082c643a  adds r0, r7, #2
 *   0x082c643c  bl #0x8309de0
 *   0x082c6440  movs r2, #0x10
 *   0x082c6442  add.w r1, r6, #0xd4
 *   0x082c6446  add.w r0, r7, #8
 *   0x082c644a  bl #0x8309de0
 *   0x082c644e  ldrb.w r3, [r6, #0xd1]
 *   0x082c6452  strb r3, [r7, #0x18]
 *   0x082c6454  mov r0, r5
 *   0x082c6456  bl #0x82abc2c
 *   0x082c645a  movs r3, #1
 *   0x082c645c  strb.w r3, [r6, #0xd0]
 *   0x082c6460  b #0x82c6272
 *   0x082c6462  movs r0, #0
 *   0x082c6464  strb.w r0, [r6, #0xd0]
 *   0x082c6468  mov r4, r0
 *   0x082c646a  b #0x82c6272
 *   0x082c646c  ldr r1, [pc, #0x14]
 *   0x082c646e  ldr r0, [pc, #0x18]
 *   0x082c6470  movw r2, #0x182b
 *   0x082c6474  bl #0x8267dd4
 *   0x082c6478  b #0x82c622c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ac00c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d312e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082c61cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c61cc;
L082c61cc:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r5 = r0;
    r7 = r6 + 0x000002E8u;
    r8 = r2;
    { int64_t _d = (int64_t)(r3) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c646c;
L082c61e4:
    switch (r3) {
    case 0: goto L082c6206;
    case 1: goto L082c6236;
    case 2: goto L082c6260;
    case 3: goto L082c627a;
    case 4: goto L082c6294;
    case 5: goto L082c62ae;
    case 6: goto L082c6328;
    case 7: goto L082c6348;
    case 8: goto L082c636a;
    case 9: goto L082c6388;
    case 10: goto L082c63c2;
    case 11: goto L082c63cc;
    case 12: goto L082c63e6;
    case 13: goto L082c646c;
    case 14: goto L082c641c;
    default: return r0; }
L082c6206:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 208)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x0000002Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 552));
    if (r3 == 0) goto L082c6230;
L082c6228:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
L082c622c:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6272;
L082c6230:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c6232:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c622c;
L082c6236:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 552));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c6230;
L082c623e:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 209)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x00000051u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c625c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c6272;
L082c6260:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d3114(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
L082c6270:
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c6272:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c627a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x0000002Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c6294:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
L082c62aa:
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c62ae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c62aa;
L082c62b6:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082c62f0;
L082c62c2:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r8 + r0;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8 + 0x00000002u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x000000D4u;
    r0 = r8 + 0x00000008u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 209));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082c62f0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 467));
    if (r3 == 0) goto L082c6320;
L082c62f6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 58));
    r2 = sh_lsl(r3, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c6320;
L082c62fe:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c6320;
L082c6306:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000043u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c6320:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c6324:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6272;
L082c6328:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000037u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 489)) = (uint8_t)r2;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c6348:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    }
    if (!fZ) {
        *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    }
    if (fZ) {
        r3 = 0x00000036u;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000012u;
    }
    r1 = r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000000u;
    }
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c636a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d312e(r0, r1, r2, r3);
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c6270;
L082c6388:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 489)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 551)) = (uint8_t)r4;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r6 ? (uint32_t)__builtin_clz(r6) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    if (!fZ) goto L082c63b2;
L082c63a2:
    r3 = 0x00000035u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
L082c63a6:
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c63b2:
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r2 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c625c;
L082c63c2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c63a6;
L082c63cc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6232;
L082c63e6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 680));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_082ac00c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c6324;
L082c63f6:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 551)) = (uint8_t)r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c6272;
L082c6408:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000324u;
    r0 = ext_082cc2b8(r0, r1, r2, r3);
    r4 = r5;
    goto L082c6272;
L082c641c:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206));
    if (r4 != 0) goto L082c6462;
L082c6422:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c6324;
L082c6432:
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + r0;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x000000D4u;
    r0 = r7 + 0x00000008u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 209));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 208)) = (uint8_t)r3;
    goto L082c6272;
L082c6462:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 208)) = (uint8_t)r0;
    r4 = r0;
    goto L082c6272;
L082c646c:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x182Bu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c622c;
    return r0;
}
