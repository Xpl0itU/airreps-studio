/*
 * func_08205ce8 — S865 CM4 image, flash 0x08205CE8, 558 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08205ce8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08205cec  sub sp, #0x24
 *   0x08205cee  mov r4, r1
 *   0x08205cf0  mov r7, r0
 *   0x08205cf2  bl #0x820c25e
 *   0x08205cf6  movs r2, #0x10
 *   0x08205cf8  movs r3, #0
 *   0x08205cfa  movs r1, #0xff
 *   0x08205cfc  add.w r0, sp, r2
 *   0x08205d00  strd r3, r3, [sp, #0x10]
 *   0x08205d04  strd r3, r3, [sp, #0x18]
 *   0x08205d08  bl #0x820c1fc
 *   0x08205d0c  movs r2, #0x10
 *   0x08205d0e  add.w r1, sp, r2
 *   0x08205d12  add.w r0, r4, #0x54
 *   0x08205d16  bl #0x820c214
 *   0x08205d1a  mov r2, r0
 *   0x08205d1c  cbnz r0, #0x8205d5e
 *   0x08205d1e  ldr r1, [pc, #0x1f8]
 *   0x08205d20  str r0, [sp, #4]
 *   0x08205d22  ldr r0, [pc, #0x1f8]
 *   0x08205d24  bl #0x8309260
 *   0x08205d28  bl #0x81d7148
 *   0x08205d2c  ldr r2, [sp, #4]
 *   0x08205d2e  cbz r0, #0x8205d38
 *   0x08205d30  ldr r1, [pc, #0x1ec]
 *   0x08205d32  ldr r0, [pc, #0x1e8]
 *   0x08205d34  bl #0x8309260
 *   0x08205d38  ldr r6, [pc, #0x1e8]
 *   0x08205d3a  ldr.w r8, [pc, #0x1e0]
 *   0x08205d3e  movs r5, #0x1f
 *   0x08205d40  subs r5, #1
 *   0x08205d42  ands r5, r5, #0xff
 *   0x08205d46  bne #0x8205d74
 *   0x08205d48  ldr.w r8, [pc, #0x204]
 *   0x08205d4c  ldr.w sb, [pc, #0x1cc]
 *   0x08205d50  mov r5, r4
 *   0x08205d52  add.w r6, r4, #0x10
 *   0x08205d56  cmp r5, r6
 *   0x08205d58  bne #0x8205d8a
 *   0x08205d5a  bl #0x81d717c
 *   0x08205d5e  ldr r3, [pc, #0x1c8]
 *   0x08205d60  ldrb r2, [r3]
 *   0x08205d62  cbnz r2, #0x8205db0
 *   0x08205d64  ldr r1, [pc, #0x1c4]
 *   0x08205d66  ldr r0, [pc, #0x1b4]
 *   0x08205d68  bl #0x8309260
 *   0x08205d6c  bl #0x820c262
 *   0x08205d70  ldr r0, [pc, #0x1bc]
 *   0x08205d72  b #0x8205e92
 *   0x08205d74  add r0, sp, #0xc
 *   0x08205d76  bl #0x81d719c
 *   0x08205d7a  cmp r0, #0
 *   0x08205d7c  beq #0x8205d40
 *   0x08205d7e  movs r2, #0
 *   0x08205d80  mov r1, r6
 *   0x08205d82  mov r0, r8
 *   0x08205d84  bl #0x8309260
 *   0x08205d88  b #0x8205d40
 *   0x08205d8a  add r0, sp, #0xc
 *   0x08205d8c  bl #0x81d719c
 *   0x08205d90  cbz r0, #0x8205d9c
 *   0x08205d92  movs r2, #0
 *   0x08205d94  mov r1, r8
 *   0x08205d96  mov r0, sb
 *   0x08205d98  bl #0x8309260
 *   0x08205d9c  ldr r3, [sp, #0xc]
 *   0x08205d9e  strb r3, [r5, #0x1a]
 *   0x08205da0  lsrs r2, r3, #8
 *   0x08205da2  strb r2, [r5, #0x1b]
 *   0x08205da4  lsrs r2, r3, #0x10
 *   0x08205da6  lsrs r3, r3, #0x18
 *   0x08205da8  strb r2, [r5, #0x1c]
 *   0x08205daa  strb r3, [r5, #0x1d]
 *   0x08205dac  adds r5, #4
 *   0x08205dae  b #0x8205d56
 *   0x08205db0  cbz r4, #0x8205e12
 *   0x08205db2  ldrb.w r3, [r4, #0x83]
 *   0x08205db6  lsls r3, r3, #0x1a
 *   0x08205db8  bpl #0x8205e12
 *   0x08205dba  ldr r6, [pc, #0x178]
 *   0x08205dbc  movs r5, #0
 *   0x08205dbe  mov r8, r6
 *   0x08205dc0  add.w sl, r7, #1
 *   0x08205dc4  mov.w fp, #0x94
 *   0x08205dc8  cmp r5, #8
 *   0x08205dca  bne #0x8205e18
 *   0x08205dcc  ldr r3, [pc, #0x168]
 *   0x08205dce  movs r6, #0
 *   0x08205dd0  mov.w fp, #0x94
 *   0x08205dd4  cmp r6, #8
 *   0x08205dd6  bne #0x8205eae
 *   0x08205dd8  ldr r1, [pc, #0x160]
 *   0x08205dda  ldr r0, [pc, #0x140]
 *   0x08205ddc  movs r2, #0
 *   0x08205dde  bl #0x8309260
 *   0x08205de2  bl #0x8204f74
 *   0x08205de6  mov r5, r0
 *   0x08205de8  cmp r0, #0
 *   0x08205dea  beq #0x8205e8c
 *   0x08205dec  ldrh.w r3, [r0, #0x8c]
 *   0x08205df0  orr r3, r3, #3
 *   0x08205df4  strh.w r3, [r0, #0x8c]
 *   0x08205df8  mov r1, r7
 *   0x08205dfa  movs r2, #7
 *   0x08205dfc  bl #0x820c1e6
 *   0x08205e00  movs r2, #0x85
 *   0x08205e02  mov r1, r4
 *   0x08205e04  adds r0, r5, #7
 *   0x08205e06  bl #0x820c1e6
 *   0x08205e0a  mov r0, r5
 *   0x08205e0c  bl #0x8204654
 *   0x08205e10  b #0x8205d6c
 *   0x08205e12  ldr r1, [pc, #0x12c]
 *   0x08205e14  movs r2, #0
 *   0x08205e16  b #0x8205d66
 *   0x08205e18  movs r2, #6
 *   0x08205e1a  adds r1, r6, #1
 *   0x08205e1c  mov r0, sl
 *   0x08205e1e  mul sb, fp, r5
 *   0x08205e22  bl #0x820c214
 *   0x08205e26  cbnz r0, #0x8205e98
 *   0x08205e28  add.w r6, sb, #7
 *   0x08205e2c  ldr r1, [pc, #0x114]
 *   0x08205e2e  ldr r0, [pc, #0xec]
 *   0x08205e30  movs r2, #1
 *   0x08205e32  mov r3, r5
 *   0x08205e34  add r6, r8
 *   0x08205e36  bl #0x8309260
 *   0x08205e3a  movs r2, #0x85
 *   0x08205e3c  mov r1, r6
 *   0x08205e3e  mov r0, r4
 *   0x08205e40  bl #0x820c214
 *   0x08205e44  cbz r0, #0x8205e8c
 *   0x08205e46  add.w r0, r8, sb
 *   0x08205e4a  bl #0x820474c
 *   0x08205e4e  movs r2, #0x85
 *   0x08205e50  mov r1, r4
 *   0x08205e52  mov r0, r6
 *   0x08205e54  bl #0x820c1e6
 *   0x08205e58  movs r3, #0x94
 *   0x08205e5a  mla r8, r3, r5, r8
 *   0x08205e5e  mov r0, r5
 *   0x08205e60  ldrh.w r3, [r8, #0x8c]
 *   0x08205e64  orr r3, r3, #3
 *   0x08205e68  strh.w r3, [r8, #0x8c]
 *   0x08205e6c  bl #0x8204a68
 *   0x08205e70  mov r0, r5
 *   0x08205e72  bl #0x82045e0
 *   0x08205e76  bl #0x8204370
 *   0x08205e7a  mov r0, r5
 *   0x08205e7c  bl #0x8204934
 *   0x08205e80  ldr r1, [pc, #0xc4]
 *   0x08205e82  ldr r0, [pc, #0x98]
 *   0x08205e84  mov r3, r5
 *   0x08205e86  movs r2, #1
 *   0x08205e88  bl #0x8309260
 *   0x08205e8c  bl #0x820c262
 *   0x08205e90  movs r0, #0
 *   0x08205e92  add sp, #0x24
 *   0x08205e94  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08205e98  add.w r1, r6, #0x6c
 *   0x08205e9c  movs r2, #6
 *   0x08205e9e  mov r0, sl
 *   0x08205ea0  bl #0x820c214
 *   0x08205ea4  adds r6, #0x94
 *   0x08205ea6  cmp r0, #0
 *   0x08205ea8  beq #0x8205e28
 *   0x08205eaa  adds r5, #1
 *   0x08205eac  b #0x8205dc8
 *   0x08205eae  mul sl, fp, r6
 *   0x08205eb2  add.w sb, r8, sl
 *   0x08205eb6  mov r0, r3
 *   0x08205eb8  movs r2, #7
 *   0x08205eba  mov r1, sb
 *   0x08205ebc  bl #0x820c214
 *   0x08205ec0  ldr r3, [pc, #0x74]
 *   0x08205ec2  cbnz r0, #0x8205f12
 *   0x08205ec4  movs r3, #0xff
 *   0x08205ec6  strb.w r3, [sb, #0x6b]
 *   0x08205eca  mov r1, r7
 *   0x08205ecc  movs r2, #7
 *   0x08205ece  mov r0, sb
 *   0x08205ed0  bl #0x820c1e6
 *   0x08205ed4  add.w r0, sl, #7
 *   0x08205ed8  mov r1, r4
 *   0x08205eda  movs r2, #0x85
 *   0x08205edc  add r0, r8
 *   0x08205ede  bl #0x820c1e6
 *   0x08205ee2  ldr r1, [pc, #0x68]
 *   0x08205ee4  ldr r0, [pc, #0x34]
 *   0x08205ee6  movs r2, #1
 *   0x08205ee8  mov r3, r6
 *   0x08205eea  bl #0x8309260
 *   0x08205eee  ldrh.w r3, [sb, #0x8c]
 *   0x08205ef2  orr r3, r3, #3
 *   0x08205ef6  strh.w r3, [sb, #0x8c]
 *   0x08205efa  mov r0, r6
 *   0x08205efc  bl #0x8204a68
 *   0x08205f00  mov r0, r6
 *   0x08205f02  bl #0x82045e0
 *   0x08205f06  bl #0x8204370
 *   0x08205f0a  mov r0, r6
 *   0x08205f0c  bl #0x8204934
 *   0x08205f10  b #0x8205e8c
 *   0x08205f12  adds r6, #1
 *   0x08205f14  b #0x8205dd4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d717c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d719c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820474c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204934(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204a68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204f74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c262(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08205ce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08205ce8;
L08205ce8:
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
    r0 = ext_0820c25e(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + r2;
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + r2;
    r0 = r4 + 0x00000054u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08205d5e;
L08205d1e:
    r1 = 0x06066883u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081d7148(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 956));
    if (r0 == 0) goto L08205d38;
L08205d30:
    r1 = 0x060668BBu;
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
L08205d38:
    r6 = 0x060668FAu;
    r8 = 0x08338C6Cu;
    r5 = 0x0000001Fu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08205d40:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205d74;
L08205d48:
    r8 = 0x06066938u;
    r9 = 0x08338C6Cu;
    r5 = r4;
    r6 = r4 + 0x00000010u;
L08205d56:
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205d8a;
L08205d5a:
    r0 = ext_081d717c(r0, r1, r2, r3);
L08205d5e:
    r3 = 0x14232515u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L08205db0;
L08205d64:
    r1 = 0x06066976u;
L08205d66:
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
L08205d6c:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08205e92;
L08205d74:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_081d719c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08205d40;
L08205d7e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08205d40;
L08205d8a:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_081d719c(r0, r1, r2, r3);
    if (r0 == 0) goto L08205d9c;
L08205d92:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
L08205d9c:
    r3 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint8_t)r3;
    r2 = sh_lsr(r3, 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint8_t)r2;
    r2 = sh_lsr(r3, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsr(r3, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08205d56;
L08205db0:
    if (r4 == 0) goto L08205e12;
L08205db2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 131));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08205e12;
L08205dba:
    r6 = 0x1423206Cu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r6;
    r10 = r7 + 0x00000001u;
    r11 = 0x00000094u;
L08205dc8:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205e18;
L08205dcc:
    r3 = 0x0830FE9Eu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = 0x00000094u;
L08205dd4:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205eae;
L08205dd8:
    r1 = 0x06066AFAu;
    r0 = 0x08338C6Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08204f74(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08205e8c;
L08205dec:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 140));
    r3 = (r3 | 0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 140)) = (uint16_t)r3;
    r1 = r7;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08204654(r0, r1, r2, r3);
    goto L08205d6c;
L08205e12:
    r1 = 0x060669D5u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08205d66;
L08205e18:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r10;
    r9 = r11 * r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08205e98;
L08205e28:
    r6 = r9 + 0x00000007u;
    r1 = 0x06066A37u;
    r0 = 0x08338C6Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r6 = r6 + r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r4;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L08205e8c;
L08205e46:
    r0 = r8 + r9;
    r0 = ext_0820474c(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000094u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 * r5 + r8;
    r0 = r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 140));
    r3 = (r3 | 0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 140)) = (uint16_t)r3;
    r0 = ext_08204a68(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082045e0(r0, r1, r2, r3);
    r0 = ext_08204370(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08204934(r0, r1, r2, r3);
    r1 = 0x06066A77u;
    r0 = 0x08338C6Cu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08205e8c:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08205e92:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08205e98:
    r1 = r6 + 0x0000006Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_0820c214(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000094u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000094u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08205e28;
L08205eaa:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08205dc8;
L08205eae:
    r10 = r11 * r6;
    r9 = r8 + r10;
    r0 = r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r3 = 0x0830FE9Eu;
    if (r0 != 0) goto L08205f12;
L08205ec4:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 107)) = (uint8_t)r3;
    r1 = r7;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r10 + 0x00000007u;
    r1 = r4;
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r8;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = 0x06066ABAu;
    r0 = 0x08338C6Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 140));
    r3 = (r3 | 0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 140)) = (uint16_t)r3;
    r0 = r6;
    r0 = ext_08204a68(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082045e0(r0, r1, r2, r3);
    r0 = ext_08204370(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08204934(r0, r1, r2, r3);
    goto L08205e8c;
L08205f12:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08205dd4;
    return r0;
}
