/*
 * func_082743c4 — S865 CM4 image, flash 0x082743C4, 420 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082743c4  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082743c8  mov r6, r0
 *   0x082743ca  sub sp, #0x18
 *   0x082743cc  mov r7, r1
 *   0x082743ce  mov r5, r2
 *   0x082743d0  mov r8, r3
 *   0x082743d2  cbz r3, #0x8274438
 *   0x082743d4  mvn r3, #0xef000000
 *   0x082743d8  cmp r1, r3
 *   0x082743da  beq #0x8274438
 *   0x082743dc  mov r0, r8
 *   0x082743de  bl #0x8281a7a
 *   0x082743e2  mov r4, r0
 *   0x082743e4  ldr.w sl, [pc, #0x1c0]
 *   0x082743e8  ldr r1, [pc, #0x17c]
 *   0x082743ea  ldr.w r3, [sl, #0x124]
 *   0x082743ee  ldr r0, [pc, #0x17c]
 *   0x082743f0  str r5, [sp]
 *   0x082743f2  strd r4, r3, [sp, #4]
 *   0x082743f6  movs r2, #4
 *   0x082743f8  mov r3, r7
 *   0x082743fa  bl #0x81fc2e4
 *   0x082743fe  mov sb, sl
 *   0x08274400  cbz r6, #0x827443c
 *   0x08274402  bl #0x8283290
 *   0x08274406  ldr r2, [pc, #0x168]
 *   0x08274408  mov.w r3, #0x4c8
 *   0x0827440c  add.w r1, r2, #0x4d
 *   0x08274410  movs r0, #0
 *   0x08274412  bl #0x81fc7fc
 *   0x08274416  movs r3, #1
 *   0x08274418  add.w r0, sl, #0x124
 *   0x0827441c  strb.w r3, [sp, #0x14]
 *   0x08274420  bl #0x8274398
 *   0x08274424  ldr r1, [pc, #0x14c]
 *   0x08274426  ldr r0, [pc, #0x150]
 *   0x08274428  add r2, sp, #0x14
 *   0x0827442a  bl #0x8272104
 *   0x0827442e  mov r4, r0
 *   0x08274430  mov r0, r4
 *   0x08274432  add sp, #0x18
 *   0x08274434  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08274438  movs r4, #0
 *   0x0827443a  b #0x82743e4
 *   0x0827443c  cbnz r4, #0x8274452
 *   0x0827443e  ldrb r2, [r5, #9]
 *   0x08274440  ldr r1, [pc, #0x138]
 *   0x08274442  ldr.w r0, [sl, #0x138]
 *   0x08274446  bl #0x8281ef2
 *   0x0827444a  ldr r3, [pc, #0x128]
 *   0x0827444c  subs r6, r0, #0
 *   0x0827444e  it eq
 *   0x08274450  mov r4, r3
 *   0x08274452  ldr r3, [pc, #0x12c]
 *   0x08274454  cmp r7, r3
 *   0x08274456  bne #0x82744f8
 *   0x08274458  cmp r4, #0
 *   0x0827445a  bne #0x82744c4
 *   0x0827445c  cmp.w r8, #0
 *   0x08274460  beq #0x82744c4
 *   0x08274462  ldrb r3, [r6, #0xb]
 *   0x08274464  cmp r3, #4
 *   0x08274466  beq #0x8274478
 *   0x08274468  mov r3, r5
 *   0x0827446a  ldr r1, [pc, #0x118]
 *   0x0827446c  ldr r0, [pc, #0xfc]
 *   0x0827446e  movs r2, #1
 *   0x08274470  bl #0x81fc2e4
 *   0x08274474  ldrb r3, [r5, #7]
 *   0x08274476  strb r3, [r6, #0xb]
 *   0x08274478  ldrsb.w r3, [r8, #7]
 *   0x0827447c  ldr r1, [pc, #0x104]
 *   0x0827447e  ldr r0, [pc, #0xec]
 *   0x08274480  strb r3, [r5, #0xa]
 *   0x08274482  movs r2, #1
 *   0x08274484  mov r3, r5
 *   0x08274486  bl #0x81fc2e4
 *   0x0827448a  ldrh.w r3, [sb, #0x136]
 *   0x0827448e  ldr r1, [pc, #0xf8]
 *   0x08274490  ldr r0, [pc, #0xd8]
 *   0x08274492  movs r2, #1
 *   0x08274494  bl #0x81fc2e4
 *   0x08274498  ldr.w r6, [sb, #0x124]
 *   0x0827449c  cbz r6, #0x82744d4
 *   0x0827449e  mov r1, r6
 *   0x082744a0  mov r2, r5
 *   0x082744a2  ldr r3, [r1], #0x13
 *   0x082744a6  str.w r3, [sb, #0x124]
 *   0x082744aa  ldrh r0, [r6, #0x14]
 *   0x082744ac  ldr r3, [pc, #0xdc]
 *   0x082744ae  bl #0x826c668
 *   0x082744b2  mov r4, r0
 *   0x082744b4  cmp r0, #0
 *   0x082744b6  beq #0x8274430
 *   0x082744b8  ldr r0, [pc, #0xd4]
 *   0x082744ba  movs r2, #0
 *   0x082744bc  mov r1, r6
 *   0x082744be  bl #0x8281ea4
 *   0x082744c2  b #0x82744d4
 *   0x082744c4  ldrb r3, [r5, #6]
 *   0x082744c6  lsls r2, r3, #0x1f
 *   0x082744c8  bpl #0x82744d0
 *   0x082744ca  ldrb r0, [r5, #9]
 *   0x082744cc  bl #0x8273b50
 *   0x082744d0  cmp r4, #0
 *   0x082744d2  beq #0x8274498
 *   0x082744d4  ldr r0, [pc, #0xb8]
 *   0x082744d6  bl #0x8274398
 *   0x082744da  ldrb r1, [r5, #8]
 *   0x082744dc  ldrb r0, [r5, #9]
 *   0x082744de  ldrb r3, [r5, #0xa]
 *   0x082744e0  strb.w r0, [sp, #0x10]
 *   0x082744e4  cmp r1, #3
 *   0x082744e6  strb.w r3, [sp, #0x11]
 *   0x082744ea  bne #0x8274520
 *   0x082744ec  ldr r0, [pc, #0xa4]
 *   0x082744ee  add r2, sp, #0x10
 *   0x082744f0  mov r1, r4
 *   0x082744f2  bl #0x8272104
 *   0x082744f6  b #0x8274532
 *   0x082744f8  ldr r3, [pc, #0x9c]
 *   0x082744fa  cmp r7, r3
 *   0x082744fc  bne #0x82744d0
 *   0x082744fe  cmp r4, #0
 *   0x08274500  bne #0x82744d4
 *   0x08274502  ldrb r3, [r6, #0xb]
 *   0x08274504  cmp r3, #4
 *   0x08274506  beq #0x8274498
 *   0x08274508  ldr r1, [pc, #0x78]
 *   0x0827450a  ldr r0, [pc, #0x60]
 *   0x0827450c  mov r3, r5
 *   0x0827450e  movs r2, #1
 *   0x08274510  bl #0x81fc2e4
 *   0x08274514  movs r2, #6
 *   0x08274516  mov r1, r5
 *   0x08274518  adds r0, r6, #5
 *   0x0827451a  bl #0x8283798
 *   0x0827451e  b #0x8274498
 *   0x08274520  cbnz r4, #0x8274550
 *   0x08274522  ldrb r3, [r5, #6]
 *   0x08274524  lsls r3, r3, #0x1b
 *   0x08274526  bmi #0x8274560
 *   0x08274528  movs r3, #1
 *   0x0827452a  add r2, sp, #0x14
 *   0x0827452c  str r3, [sp, #0x14]
 *   0x0827452e  bl #0x8273a44
 *   0x08274532  mvn r3, #0xef000000
 *   0x08274536  cmp r7, r3
 *   0x08274538  bne #0x8274540
 *   0x0827453a  cmp r4, #0
 *   0x0827453c  bne.w #0x8274430
 *   0x08274540  ldr r2, [pc, #0x58]
 *   0x08274542  movw r3, #0x50d
 *   0x08274546  mov r1, r5
 *   0x08274548  movs r0, #0
 *   0x0827454a  bl #0x82824b0
 *   0x0827454e  b #0x8274430
 *   0x08274550  cmp r1, #2
 *   0x08274552  bne #0x827455c
 *   0x08274554  ldr r0, [pc, #0x48]
 *   0x08274556  add r2, sp, #0x10
 *   0x08274558  mov r1, r4
 *   0x0827455a  b #0x82744f2
 *   0x0827455c  cmp r1, #1
 *   0x0827455e  bne #0x8274532
 *   0x08274560  ldr r0, [pc, #0x40]
 *   0x08274562  movs r2, #0
 *   0x08274564  mov r1, r4
 *   0x08274566  b #0x82744f2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273a44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082743c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082743c4;
L082743c4:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r5 = r2;
    r8 = r3;
    if (r3 == 0) goto L08274438;
L082743d4:
    r3 = ~0xEF000000u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274438;
L082743dc:
    r0 = r8;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r4 = r0;
L082743e4:
    r10 = 0x14241518u;
    r1 = 0x060482FAu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 292));
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 972)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r9 = r10;
    if (r6 == 0) goto L0827443c;
L08274402:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D73B3u;
    r3 = 0x000004C8u;
    r1 = r2 + 0x0000004Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10 + 0x00000124u;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_08274398(r0, r1, r2, r3);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
L08274430:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08274438:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082743e4;
L0827443c:
    if (r4 != 0) goto L08274452;
L0827443e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 312));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r3;
    }
L08274452:
    r3 = 0x0C002036u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082744f8;
L08274458:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082744c4;
L0827445c:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082744c4;
L08274462:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274478;
L08274468:
    r3 = r5;
    r1 = 0x06048251u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11)) = (uint8_t)r3;
L08274478:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r8 + 7)));
    r1 = 0x06048251u;
    r0 = 0x0830F803u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 310));
    r1 = 0x0604820Cu;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08274498:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 292));
    if (r6 == 0) goto L082744d4;
L0827449e:
    r1 = r6;
    r2 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 19;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 292)) = (uint32_t)r3;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r3 = 0x082743C5u;
    r0 = ext_0826c668(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274430;
L082744b8:
    r0 = 0x1424163Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    goto L082744d4;
L082744c4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082744d0;
L082744ca:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r0 = ext_08273b50(r0, r1, r2, r3);
L082744d0:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274498;
L082744d4:
    r0 = 0x1424163Cu;
    r0 = ext_08274398(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r3;
    if (!fZ) goto L08274520;
L082744ec:
    r0 = 0x10000035u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = r4;
L082744f2:
    r0 = ext_08272104(r0, r1, r2, r3);
    goto L08274532;
L082744f8:
    r3 = 0x0C002035u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082744d0;
L082744fe:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082744d4;
L08274502:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274498;
L08274508:
    r1 = 0x06048251u;
    r0 = 0x0830F803u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r6) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L08274498;
L08274520:
    if (r4 != 0) goto L08274550;
L08274522:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08274560;
L08274528:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_08273a44(r0, r1, r2, r3);
L08274532:
    r3 = ~0xEF000000u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274540;
L0827453a:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274430;
L08274540:
    r2 = 0x0832C54Fu;
    r3 = 0x050Du;
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L08274430;
L08274550:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827455c;
L08274554:
    r0 = 0x10000021u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = r4;
    goto L082744f2;
L0827455c:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274532;
L08274560:
    r0 = 0x10000006u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    goto L082744f2;
    return r0;
}
