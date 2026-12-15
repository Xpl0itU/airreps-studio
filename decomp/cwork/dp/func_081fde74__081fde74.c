/*
 * func_081fde74 — S865 CM4 image, flash 0x081FDE74, 342 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fde74  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x081fde78  mov r5, r0
 *   0x081fde7a  mov r7, r1
 *   0x081fde7c  ldrb r6, [r0, #0xc]
 *   0x081fde7e  bl #0x81ff37c
 *   0x081fde82  ldr r3, [r5]
 *   0x081fde84  str r3, [sp, #8]
 *   0x081fde86  ldr r3, [r5, #8]
 *   0x081fde88  ldr r1, [pc, #0x140]
 *   0x081fde8a  mov r4, r0
 *   0x081fde8c  strd r6, r3, [sp]
 *   0x081fde90  ldr r0, [pc, #0x13c]
 *   0x081fde92  mov r3, r7
 *   0x081fde94  movs r2, #4
 *   0x081fde96  bl #0x8309260
 *   0x081fde9a  cmp r4, #0
 *   0x081fde9c  beq #0x81fdf9c
 *   0x081fde9e  cmp r7, #0
 *   0x081fdea0  beq #0x81fdfa0
 *   0x081fdea2  cmp r6, #0
 *   0x081fdea4  bne #0x81fdf9c
 *   0x081fdea6  ldrb r3, [r4, #0xc]
 *   0x081fdea8  cbz r3, #0x81fdebc
 *   0x081fdeaa  ldr r0, [r4]
 *   0x081fdeac  bl #0x82753e4
 *   0x081fdeb0  ldr r1, [pc, #0x120]
 *   0x081fdeb2  mov r3, r0
 *   0x081fdeb4  movs r2, #1
 *   0x081fdeb6  ldr r0, [pc, #0x118]
 *   0x081fdeb8  bl #0x8309260
 *   0x081fdebc  ldrb r3, [r4, #0xa]
 *   0x081fdebe  cmp r3, #4
 *   0x081fdec0  bhi #0x81fdecc
 *   0x081fdec2  ldr r4, [pc, #0x114]
 *   0x081fdec4  mov r0, r4
 *   0x081fdec6  add sp, #0x10
 *   0x081fdec8  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x081fdecc  ldrb r3, [r4, #0xb]
 *   0x081fdece  cmp r3, #1
 *   0x081fded0  beq #0x81fdedc
 *   0x081fded2  movs r1, #1
 *   0x081fded4  adds r0, r4, #4
 *   0x081fded6  bl #0x81fef84
 *   0x081fdeda  b #0x81fdec2
 *   0x081fdedc  ldrb r3, [r5, #0xe]
 *   0x081fdede  cmp r3, #0
 *   0x081fdee0  beq #0x81fdec2
 *   0x081fdee2  movs r6, #0
 *   0x081fdee4  ldr r4, [pc, #0xf4]
 *   0x081fdee6  mov r7, r6
 *   0x081fdee8  mov.w r8, #2
 *   0x081fdeec  cmp r6, #5
 *   0x081fdeee  bne #0x81fdf04
 *   0x081fdef0  ldr r6, [pc, #0xec]
 *   0x081fdef2  ldrb r3, [r6]
 *   0x081fdef4  lsls r3, r3, #0x1d
 *   0x081fdef6  bpl #0x81fdf48
 *   0x081fdef8  ldr r1, [pc, #0xe8]
 *   0x081fdefa  ldr r0, [pc, #0xd4]
 *   0x081fdefc  movs r2, #0
 *   0x081fdefe  bl #0x8309260
 *   0x081fdf02  b #0x81fdec2
 *   0x081fdf04  cmp r5, r4
 *   0x081fdf06  beq #0x81fdf2a
 *   0x081fdf08  ldrb r2, [r4, #0xd]
 *   0x081fdf0a  cmp r2, #3
 *   0x081fdf0c  beq #0x81fdf16
 *   0x081fdf0e  ldrb r3, [r4, #0xc]
 *   0x081fdf10  cbnz r2, #0x81fdf42
 *   0x081fdf12  cmp r3, #1
 *   0x081fdf14  bls #0x81fdf42
 *   0x081fdf16  ldrb r3, [r4, #0xc]
 *   0x081fdf18  strb r7, [r4, #0xd]
 *   0x081fdf1a  cbnz r3, #0x81fdf30
 *   0x081fdf1c  strb.w r8, [r4, #0xf]
 *   0x081fdf20  mov r2, r3
 *   0x081fdf22  mov r1, r4
 *   0x081fdf24  movs r0, #8
 *   0x081fdf26  bl #0x81ffbf0
 *   0x081fdf2a  adds r6, #1
 *   0x081fdf2c  adds r4, #0x10
 *   0x081fdf2e  b #0x81fdeec
 *   0x081fdf30  ldr r3, [pc, #0xac]
 *   0x081fdf32  add.w r6, r3, r6, lsl #4
 *   0x081fdf36  movs r3, #1
 *   0x081fdf38  strb r3, [r6, #0x17]
 *   0x081fdf3a  mov r0, r4
 *   0x081fdf3c  bl #0x81fdd20
 *   0x081fdf40  b #0x81fdec2
 *   0x081fdf42  cmp r3, #0
 *   0x081fdf44  beq #0x81fdf2a
 *   0x081fdf46  b #0x81fdec2
 *   0x081fdf48  bl #0x820204c
 *   0x081fdf4c  cmp r0, #2
 *   0x081fdf4e  bne #0x81fdec2
 *   0x081fdf50  ldr r0, [r5, #8]
 *   0x081fdf52  movs r1, #0x50
 *   0x081fdf54  bl #0x829552c
 *   0x081fdf58  ldrb r3, [r6]
 *   0x081fdf5a  mov r4, r0
 *   0x081fdf5c  cbz r0, #0x81fdf8e
 *   0x081fdf5e  orr r3, r3, #8
 *   0x081fdf62  strb r3, [r6]
 *   0x081fdf64  str r5, [r6, #4]
 *   0x081fdf66  ldr r1, [pc, #0x80]
 *   0x081fdf68  ldr r0, [pc, #0x64]
 *   0x081fdf6a  mov r3, r4
 *   0x081fdf6c  movs r2, #1
 *   0x081fdf6e  bl #0x8309260
 *   0x081fdf72  cmp r4, #0
 *   0x081fdf74  beq #0x81fdec4
 *   0x081fdf76  ldr r2, [pc, #0x68]
 *   0x081fdf78  ldr r1, [pc, #0x70]
 *   0x081fdf7a  ldrb r3, [r2]
 *   0x081fdf7c  ldr r0, [pc, #0x50]
 *   0x081fdf7e  orr r3, r3, #2
 *   0x081fdf82  strb r3, [r2]
 *   0x081fdf84  mov r3, r4
 *   0x081fdf86  movs r2, #1
 *   0x081fdf88  bl #0x8309260
 *   0x081fdf8c  b #0x81fdec4
 *   0x081fdf8e  and r3, r3, #0xf7
 *   0x081fdf92  orr r3, r3, #0x40
 *   0x081fdf96  str r0, [r6, #4]
 *   0x081fdf98  strb r3, [r6]
 *   0x081fdf9a  b #0x81fdf66
 *   0x081fdf9c  cmp r7, #0
 *   0x081fdf9e  bne #0x81fdec2
 *   0x081fdfa0  subs r6, #2
 *   0x081fdfa2  cmp r6, #1
 *   0x081fdfa4  bhi #0x81fdec2
 *   0x081fdfa6  ldrb r1, [r5, #0xf]
 *   0x081fdfa8  ldr r0, [r5, #8]
 *   0x081fdfaa  and r1, r1, #7
 *   0x081fdfae  lsls r1, r1, #1
 *   0x081fdfb0  orr r1, r1, #0x40
 *   0x081fdfb4  bl #0x829552c
 *   0x081fdfb8  mov r4, r0
 *   0x081fdfba  cmp r0, #0
 *   0x081fdfbc  bne #0x81fdf76
 *   0x081fdfbe  ldr r2, [pc, #0x20]
 *   0x081fdfc0  ldrb r3, [r2]
 *   0x081fdfc2  orr r3, r3, #0x40
 *   0x081fdfc6  strb r3, [r2]
 *   0x081fdfc8  b #0x81fdec4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fef84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff37c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ffbf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820204c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082753e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829552c(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081fde74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fde74;
L081fde74:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = r1;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r0 = ext_081ff37c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x0605DFC5u;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    r0 = 0x08338C50u;
    r3 = r7;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdf9c;
L081fde9e:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdfa0;
L081fdea2:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fdf9c;
L081fdea6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r3 == 0) goto L081fdebc;
L081fdeaa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082753e4(r0, r1, r2, r3);
    r1 = 0x0605E038u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081fdebc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fdecc;
L081fdec2:
    r4 = 0x03FFFFF1u;
L081fdec4:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fdecc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdedc;
L081fded2:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fef84(r0, r1, r2, r3);
    goto L081fdec2;
L081fdedc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdec2;
L081fdee2:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x14231EF0u;
    r7 = r6;
    r8 = 0x00000002u;
L081fdeec:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fdf04;
L081fdef0:
    r6 = 0x14231EE8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fdf48;
L081fdef8:
    r1 = 0x0605E082u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fdec2;
L081fdf04:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdf2a;
L081fdf08:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdf16;
L081fdf0e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r2 != 0) goto L081fdf42;
L081fdf12:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081fdf42;
L081fdf16:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r7;
    if (r3 != 0) goto L081fdf30;
L081fdf1c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r8;
    r2 = r3;
    r1 = r4;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ffbf0(r0, r1, r2, r3);
L081fdf2a:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081fdeec;
L081fdf30:
    r3 = 0x14231EE8u;
    r6 = r3 + sh_lsl(r6, 4u);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 23)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_081fdd20(r0, r1, r2, r3);
    goto L081fdec2;
L081fdf42:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdf2a;
L081fdf46:
    goto L081fdec2;
L081fdf48:
    r0 = ext_0820204c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fdec2;
L081fdf50:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x00000050u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829552c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = r0;
    if (r0 == 0) goto L081fdf8e;
L081fdf5e:
    r3 = (r3 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r5;
L081fdf66:
    r1 = 0x0605E0C2u;
    r0 = 0x08338C50u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fdec4;
L081fdf76:
    r2 = 0x14231EE8u;
    r1 = 0x0605E10Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x08338C50u;
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fdec4;
L081fdf8e:
    r3 = (r3 & 0x000000F7u);
    r3 = (r3 | 0x00000040u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    goto L081fdf66;
L081fdf9c:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fdec2;
L081fdfa0:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fdec2;
L081fdfa6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = (r1 & 0x00000007u);
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 | 0x00000040u);
    r0 = ext_0829552c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fdf76;
L081fdfbe:
    r2 = 0x14231EE8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    goto L081fdec4;
    return r0;
}
