/*
 * func_081dce68 — S865 CM4 image, flash 0x081DCE68, 516 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081dce68  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x081dce6c  sub sp, #0x14
 *   0x081dce6e  mov r6, r1
 *   0x081dce70  strb.w r0, [sp, #0xf]
 *   0x081dce74  mov r7, r2
 *   0x081dce76  cbnz r2, #0x81dcec8
 *   0x081dce78  ldr r4, [pc, #0x1f0]
 *   0x081dce7a  ldr r5, [pc, #0x1f4]
 *   0x081dce7c  ldr r3, [r4]
 *   0x081dce7e  ldr r1, [pc, #0x1f4]
 *   0x081dce80  ldr r0, [pc, #0x1f4]
 *   0x081dce82  movs r2, #1
 *   0x081dce84  bl #0x8309260
 *   0x081dce88  ldr r2, [r5]
 *   0x081dce8a  ldr r1, [pc, #0x1f0]
 *   0x081dce8c  cmp r2, r6
 *   0x081dce8e  sub.w r3, r6, r2
 *   0x081dce92  bhs #0x81dcece
 *   0x081dce94  ldr r0, [r1]
 *   0x081dce96  cmp r3, r0
 *   0x081dce98  bls #0x81dcece
 *   0x081dce9a  ldr r1, [pc, #0x1e4]
 *   0x081dce9c  ldr r0, [pc, #0x1d8]
 *   0x081dce9e  movs r2, #1
 *   0x081dcea0  bl #0x8309260
 *   0x081dcea4  str r7, [r4]
 *   0x081dcea6  ldr r3, [r4]
 *   0x081dcea8  str r6, [r5]
 *   0x081dceaa  ldrb.w r5, [sp, #0xf]
 *   0x081dceae  cmp r3, #0
 *   0x081dceb0  bne #0x81dcf1c
 *   0x081dceb2  cbnz r5, #0x81dcf0a
 *   0x081dceb4  movs r3, #7
 *   0x081dceb6  str r3, [r4]
 *   0x081dceb8  ldr r3, [r4]
 *   0x081dceba  str r3, [sp]
 *   0x081dcebc  ldr r1, [pc, #0x1c4]
 *   0x081dcebe  ldr r0, [pc, #0x1b8]
 *   0x081dcec0  mov r3, r5
 *   0x081dcec2  movs r2, #2
 *   0x081dcec4  bl #0x8309260
 *   0x081dcec8  add sp, #0x14
 *   0x081dceca  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x081dcece  ldr r1, [r1]
 *   0x081dced0  cmp r3, r1
 *   0x081dced2  bls #0x81dcee4
 *   0x081dced4  ldr r1, [pc, #0x1b0]
 *   0x081dced6  ldr r0, [pc, #0x1a0]
 *   0x081dced8  movs r2, #1
 *   0x081dceda  bl #0x8309260
 *   0x081dcede  movs r3, #0
 *   0x081dcee0  str r3, [r4]
 *   0x081dcee2  b #0x81dcea6
 *   0x081dcee4  ldr r1, [pc, #0x1a4]
 *   0x081dcee6  cmp r2, r6
 *   0x081dcee8  ldr r1, [r1]
 *   0x081dceea  bhs #0x81dcf00
 *   0x081dceec  cmp r3, r1
 *   0x081dceee  bhs #0x81dcea6
 *   0x081dcef0  ldr r1, [pc, #0x19c]
 *   0x081dcef2  movs r2, #1
 *   0x081dcef4  ldr r0, [pc, #0x180]
 *   0x081dcef6  bl #0x8309260
 *   0x081dcefa  movs r3, #0
 *   0x081dcefc  str r3, [r4]
 *   0x081dcefe  b #0x81dcec8
 *   0x081dcf00  cmp r3, r1
 *   0x081dcf02  bhs #0x81dcea6
 *   0x081dcf04  ldr r1, [pc, #0x18c]
 *   0x081dcf06  movs r2, #1
 *   0x081dcf08  b #0x81dcef4
 *   0x081dcf0a  cmp r5, #1
 *   0x081dcf0c  bne #0x81dcf14
 *   0x081dcf0e  mov.w r3, #0x318
 *   0x081dcf12  b #0x81dceb6
 *   0x081dcf14  cmp r5, #2
 *   0x081dcf16  bne #0x81dceb8
 *   0x081dcf18  movs r3, #0xe0
 *   0x081dcf1a  b #0x81dceb6
 *   0x081dcf1c  cmp r5, #0
 *   0x081dcf1e  bne #0x81dcfaa
 *   0x081dcf20  bic r3, r3, #0x4f
 *   0x081dcf24  ldr r1, [pc, #0x170]
 *   0x081dcf26  ldr r0, [pc, #0x150]
 *   0x081dcf28  str r3, [r4]
 *   0x081dcf2a  movs r2, #1
 *   0x081dcf2c  bl #0x8309260
 *   0x081dcf30  ldr r3, [r4]
 *   0x081dcf32  ands r8, r3, #0x20
 *   0x081dcf36  beq #0x81dcf50
 *   0x081dcf38  ldr r3, [pc, #0x160]
 *   0x081dcf3a  ldr r0, [r3]
 *   0x081dcf3c  bl #0x81cd36a
 *   0x081dcf40  ldr r1, [pc, #0x15c]
 *   0x081dcf42  mov r3, r0
 *   0x081dcf44  movs r2, #1
 *   0x081dcf46  ldr r0, [pc, #0x130]
 *   0x081dcf48  bl #0x8309260
 *   0x081dcf4c  str r5, [r4]
 *   0x081dcf4e  b #0x81dcf64
 *   0x081dcf50  ands r5, r3, #0x80
 *   0x081dcf54  beq #0x81dcf92
 *   0x081dcf56  ldr r1, [pc, #0x14c]
 *   0x081dcf58  ldr r0, [pc, #0x11c]
 *   0x081dcf5a  mov r2, r8
 *   0x081dcf5c  bl #0x8309260
 *   0x081dcf60  str.w r8, [r4]
 *   0x081dcf64  movs r5, #3
 *   0x081dcf66  ldr r3, [pc, #0x140]
 *   0x081dcf68  ldrb r3, [r3, #0x17]
 *   0x081dcf6a  cbz r3, #0x81dcf74
 *   0x081dcf6c  cmp r5, #2
 *   0x081dcf6e  ite eq
 *   0x081dcf70  movs r5, #3
 *   0x081dcf72  movs r5, #2
 *   0x081dcf74  ldrb.w r2, [sp, #0xf]
 *   0x081dcf78  ldr r1, [pc, #0x130]
 *   0x081dcf7a  add.w r3, r1, r2, lsl #3
 *   0x081dcf7e  strb.w r7, [r1, r2, lsl #3]
 *   0x081dcf82  strb r2, [r3, #2]
 *   0x081dcf84  strb r5, [r3, #1]
 *   0x081dcf86  str r6, [r3, #4]
 *   0x081dcf88  add.w r0, sp, #0xf
 *   0x081dcf8c  bl #0x81dcc04
 *   0x081dcf90  b #0x81dcec8
 *   0x081dcf92  lsls r0, r3, #0x17
 *   0x081dcf94  bpl #0x81dcfa6
 *   0x081dcf96  ldr r3, [pc, #0x104]
 *   0x081dcf98  ldr r0, [r3]
 *   0x081dcf9a  bl #0x81cd36a
 *   0x081dcf9e  ldr r1, [pc, #0x110]
 *   0x081dcfa0  mov r3, r0
 *   0x081dcfa2  movs r2, #1
 *   0x081dcfa4  b #0x81dcf46
 *   0x081dcfa6  movs r3, #7
 *   0x081dcfa8  b #0x81dcefc
 *   0x081dcfaa  cmp r5, #1
 *   0x081dcfac  bne #0x81dcffc
 *   0x081dcfae  bic r3, r3, #0x39c
 *   0x081dcfb2  ldr r1, [pc, #0x100]
 *   0x081dcfb4  ldr r0, [pc, #0xc0]
 *   0x081dcfb6  str r3, [r4]
 *   0x081dcfb8  mov r2, r5
 *   0x081dcfba  bl #0x8309260
 *   0x081dcfbe  ldr r3, [r4]
 *   0x081dcfc0  lsls r1, r3, #0x1e
 *   0x081dcfc2  bpl #0x81dcfe4
 *   0x081dcfc4  ldr r1, [pc, #0xf0]
 *   0x081dcfc6  ldrb.w r3, [sp, #0xf]
 *   0x081dcfca  ldr r2, [pc, #0xf0]
 *   0x081dcfcc  ldr r1, [r1]
 *   0x081dcfce  ldr r0, [pc, #0xf0]
 *   0x081dcfd0  ldr r0, [r0]
 *   0x081dcfd2  bl #0x81cd35c
 *   0x081dcfd6  ldrb.w r2, [sp, #0xf]
 *   0x081dcfda  ldr r3, [pc, #0xd0]
 *   0x081dcfdc  add.w r3, r3, r2, lsl #3
 *   0x081dcfe0  str r6, [r3, #4]
 *   0x081dcfe2  b #0x81dcec8
 *   0x081dcfe4  lsls r2, r3, #0x19
 *   0x081dcfe6  bpl #0x81dcff6
 *   0x081dcfe8  ldr r1, [pc, #0xd8]
 *   0x081dcfea  ldrb.w r3, [sp, #0xf]
 *   0x081dcfee  ldr r2, [pc, #0xd8]
 *   0x081dcff0  ldr r1, [r1]
 *   0x081dcff2  ldr r0, [pc, #0xa8]
 *   0x081dcff4  b #0x81dcfd0
 *   0x081dcff6  mov.w r3, #0x318
 *   0x081dcffa  b #0x81dcefc
 *   0x081dcffc  cmp r5, #2
 *   0x081dcffe  bne.w #0x81dcec8
 *   0x081dd002  bic r3, r3, #0x1e2
 *   0x081dd006  ldr r1, [pc, #0xc4]
 *   0x081dd008  ldr r0, [pc, #0x6c]
 *   0x081dd00a  str r3, [r4]
 *   0x081dd00c  movs r2, #1
 *   0x081dd00e  bl #0x8309260
 *   0x081dd012  ldr r3, [r4]
 *   0x081dd014  ands r8, r3, #1
 *   0x081dd018  beq #0x81dd034
 *   0x081dd01a  ldr r3, [pc, #0xa4]
 *   0x081dd01c  ldr r0, [r3]
 *   0x081dd01e  bl #0x81cd36a
 *   0x081dd022  ldr r1, [pc, #0xac]
 *   0x081dd024  mov r3, r0
 *   0x081dd026  movs r2, #1
 *   0x081dd028  ldr r0, [pc, #0x4c]
 *   0x081dd02a  bl #0x8309260
 *   0x081dd02e  movs r3, #0
 *   0x081dd030  str r3, [r4]
 *   0x081dd032  b #0x81dcf66
 *   0x081dd034  ands sb, r3, #4
 *   0x081dd038  beq #0x81dd04a
 *   0x081dd03a  ldr r1, [pc, #0x98]
 *   0x081dd03c  ldr r0, [pc, #0x38]
 *   0x081dd03e  mov r2, r8
 *   0x081dd040  bl #0x8309260
 *   0x081dd044  str.w r8, [r4]
 *   0x081dd048  b #0x81dcf66
 *   0x081dd04a  lsls r3, r3, #0x1c
 *   0x081dd04c  bpl #0x81dd068
 *   0x081dd04e  ldr r3, [pc, #0x70]
 *   0x081dd050  ldr r0, [r3]
 *   0x081dd052  bl #0x81cd36a
 *   0x081dd056  ldr r1, [pc, #0x80]
 *   0x081dd058  mov r3, r0
 *   0x081dd05a  movs r2, #1
 *   0x081dd05c  ldr r0, [pc, #0x18]
 *   0x081dd05e  bl #0x8309260
 *   0x081dd062  str.w sb, [r4]
 *   0x081dd066  b #0x81dcf66
 *   0x081dd068  movs r3, #0xe0
 *   0x081dd06a  b #0x81dcefc
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd35c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd36a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dcc04(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081dce68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dce68;
L081dce68:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r0;
    r7 = r2;
    if (r2 != 0) goto L081dcec8;
L081dce78:
    r4 = 0x1420A7E8u;
    r5 = 0x1420A7D0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060101C3u;
    r0 = 0x08338DBCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x1420A7F0u;
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6 - r2;
    if (fC) goto L081dcece;
L081dce94:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081dcece;
L081dce9a:
    r1 = 0x06010209u;
    r0 = 0x08338DBCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
L081dcea6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    r5 = *(volatile uint8_t *)((_frame + 991));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dcf1c;
L081dceb2:
    if (r5 != 0) goto L081dcf0a;
L081dceb4:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dceb6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L081dceb8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0601031Bu;
    r0 = 0x08338DBCu;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081dcec8:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L081dcece:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081dcee4;
L081dced4:
    r1 = 0x0601024Du;
    r0 = 0x08338DBCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    goto L081dcea6;
L081dcee4:
    r1 = 0x1420A7E0u;
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    if (fC) goto L081dcf00;
L081dceec:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081dcea6;
L081dcef0:
    r1 = 0x06010291u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dcef4:
    r0 = 0x08338DBCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dcefc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    goto L081dcec8;
L081dcf00:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081dcea6;
L081dcf04:
    r1 = 0x060102D6u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dcef4;
L081dcf0a:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dcf14;
L081dcf0e:
    r3 = 0x00000318u;
    goto L081dceb6;
L081dcf14:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dceb8;
L081dcf18:
    r3 = 0x000000E0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dceb6;
L081dcf1c:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dcfaa;
L081dcf20:
    r3 = (r3 & ~0x0000004Fu);
    r1 = 0x06010368u;
    r0 = 0x08338DBCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r8 = (r3 & 0x00000020u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dcf50;
L081dcf38:
    r3 = 0x1420A388u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081cd36a(r0, r1, r2, r3);
    r1 = 0x060103B4u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dcf46:
    r0 = 0x08338DBCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    goto L081dcf64;
L081dcf50:
    r5 = (r3 & 0x00000080u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dcf92;
L081dcf56:
    r1 = 0x060103FBu;
    r0 = 0x08338DBCu;
    r2 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r8;
L081dcf64:
    r5 = 0x00000003u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dcf66:
    r3 = 0x1420A6F4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23));
    if (r3 == 0) goto L081dcf74;
L081dcf6c:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = 0x00000003u;
    }
    if (!fZ) {
        r5 = 0x00000002u;
    }
L081dcf74:
    r2 = *(volatile uint8_t *)((_frame + 991));
    r1 = 0x1420A77Cu;
    r3 = r1 + sh_lsl(r2, 3u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + (r2 << 3))) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Fu;
    r0 = ext_081dcc04(r0, r1, r2, r3);
    goto L081dcec8;
L081dcf92:
    r0 = sh_lsl(r3, 0x00000017u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dcfa6;
L081dcf96:
    r3 = 0x1420A388u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081cd36a(r0, r1, r2, r3);
    r1 = 0x06010433u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dcf46;
L081dcfa6:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dcefc;
L081dcfaa:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dcffc;
L081dcfae:
    r3 = (r3 & ~0x0000039Cu);
    r1 = 0x0601047Au;
    r0 = 0x08338DBCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = sh_lsl(r3, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dcfe4;
L081dcfc4:
    r1 = 0x1420A7ECu;
    r3 = *(volatile uint8_t *)((_frame + 991));
    r2 = 0x081DCDC9u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = 0x1420A38Cu;
L081dcfd0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_081cd35c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 991));
    r3 = 0x1420A77Cu;
    r3 = r3 + sh_lsl(r2, 3u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r6;
    goto L081dcec8;
L081dcfe4:
    r2 = sh_lsl(r3, 0x00000019u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dcff6;
L081dcfe8:
    r1 = 0x1420A7E4u;
    r3 = *(volatile uint8_t *)((_frame + 991));
    r2 = 0x081DCE19u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = 0x1420A388u;
    goto L081dcfd0;
L081dcff6:
    r3 = 0x00000318u;
    goto L081dcefc;
L081dcffc:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dcec8;
L081dd002:
    r3 = (r3 & ~0x000001E2u);
    r1 = 0x060104C6u;
    r0 = 0x08338DBCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r8 = (r3 & 0x00000001u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dd034;
L081dd01a:
    r3 = 0x1420A38Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081cd36a(r0, r1, r2, r3);
    r1 = 0x06010512u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338DBCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    goto L081dcf66;
L081dd034:
    r9 = (r3 & 0x00000004u);
    _res = r9;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dd04a;
L081dd03a:
    r1 = 0x06010557u;
    r0 = 0x08338DBCu;
    r2 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r8;
    goto L081dcf66;
L081dd04a:
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dd068;
L081dd04e:
    r3 = 0x1420A38Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081cd36a(r0, r1, r2, r3);
    r1 = 0x0601058Du;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338DBCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r9;
    goto L081dcf66;
L081dd068:
    r3 = 0x000000E0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dcefc;
    return r0;
}
