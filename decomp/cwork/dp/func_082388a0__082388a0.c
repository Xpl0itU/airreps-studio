/*
 * func_082388a0 — S865 CM4 image, flash 0x082388A0, 540 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082388a0  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x082388a4  mov r8, r0
 *   0x082388a6  sub sp, #0x1c
 *   0x082388a8  mov sb, r1
 *   0x082388aa  mov r4, r2
 *   0x082388ac  cbz r3, #0x8238912
 *   0x082388ae  ldrh r6, [r3]
 *   0x082388b0  ldr r0, [pc, #0x208]
 *   0x082388b2  lsrs r7, r6, #8
 *   0x082388b4  uxtb r6, r6
 *   0x082388b6  strd r1, r2, [sp, #4]
 *   0x082388ba  str r6, [sp]
 *   0x082388bc  ldr r1, [pc, #0x200]
 *   0x082388be  movs r2, #4
 *   0x082388c0  mov r3, r7
 *   0x082388c2  bl #0x8309260
 *   0x082388c6  ldr r1, [pc, #0x1fc]
 *   0x082388c8  movs r2, #0
 *   0x082388ca  mov r5, r1
 *   0x082388cc  cmp r2, #0x10
 *   0x082388ce  uxtb r3, r2
 *   0x082388d0  bne #0x82388d8
 *   0x082388d2  movs r2, #0
 *   0x082388d4  mov r8, r2
 *   0x082388d6  b #0x82388fa
 *   0x082388d8  ldrsb.w r0, [r1, #1]
 *   0x082388dc  cmp r0, r8
 *   0x082388de  bne #0x8238918
 *   0x082388e0  ldrb r0, [r1, #0xc]
 *   0x082388e2  cmp r0, r7
 *   0x082388e4  bne #0x8238918
 *   0x082388e6  ldrb r0, [r1, #0xd]
 *   0x082388e8  cmp r0, r6
 *   0x082388ea  bne #0x8238918
 *   0x082388ec  ldrb r0, [r1]
 *   0x082388ee  cbz r0, #0x8238918
 *   0x082388f0  movs r1, #0x4c
 *   0x082388f2  mla r2, r1, r2, r5
 *   0x082388f6  ldrd r8, r2, [r2, #0x44]
 *   0x082388fa  cmp r3, #0xf
 *   0x082388fc  bhi #0x8238912
 *   0x082388fe  cmp.w sb, #8
 *   0x08238902  beq #0x823898e
 *   0x08238904  bhi #0x823891e
 *   0x08238906  cmp.w sb, #0
 *   0x0823890a  beq #0x823892e
 *   0x0823890c  cmp.w sb, #3
 *   0x08238910  beq #0x8238a02
 *   0x08238912  add sp, #0x1c
 *   0x08238914  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08238918  adds r2, #1
 *   0x0823891a  adds r1, #0x4c
 *   0x0823891c  b #0x82388cc
 *   0x0823891e  cmp.w sb, #0xc
 *   0x08238922  bne #0x8238912
 *   0x08238924  cmp r4, #3
 *   0x08238926  bne #0x8238912
 *   0x08238928  movs r1, #0
 *   0x0823892a  movs r0, #5
 *   0x0823892c  b #0x8238958
 *   0x0823892e  cmp r4, #2
 *   0x08238930  bne #0x8238962
 *   0x08238932  movs r1, #0x4c
 *   0x08238934  muls r3, r1, r3
 *   0x08238936  ldrb r1, [r5, r3]
 *   0x08238938  cmp r1, #2
 *   0x0823893a  itt eq
 *   0x0823893c  movs r1, #1
 *   0x0823893e  strb r1, [r5, r3]
 *   0x08238940  ldr r1, [pc, #0x184]
 *   0x08238942  movs r3, #0x14
 *   0x08238944  mla r3, r3, r7, r1
 *   0x08238948  ldr r3, [r3, #4]
 *   0x0823894a  cbz r3, #0x8238954
 *   0x0823894c  mov r0, r6
 *   0x0823894e  str r2, [sp, #0x14]
 *   0x08238950  blx r3
 *   0x08238952  ldr r2, [sp, #0x14]
 *   0x08238954  movs r1, #0
 *   0x08238956  movs r0, #1
 *   0x08238958  mov r3, r8
 *   0x0823895a  add sp, #0x1c
 *   0x0823895c  pop.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x08238960  bx r3
 *   0x08238962  cmp r4, #3
 *   0x08238964  bne #0x8238912
 *   0x08238966  movs r1, #0x4c
 *   0x08238968  muls r3, r1, r3
 *   0x0823896a  ldrb r1, [r5, r3]
 *   0x0823896c  cmp r1, #4
 *   0x0823896e  itt eq
 *   0x08238970  movs r1, #1
 *   0x08238972  strb r1, [r5, r3]
 *   0x08238974  ldr r1, [pc, #0x150]
 *   0x08238976  movs r3, #0x14
 *   0x08238978  mla r3, r3, r7, r1
 *   0x0823897c  ldr r3, [r3, #4]
 *   0x0823897e  cbz r3, #0x8238988
 *   0x08238980  mov r0, r6
 *   0x08238982  str r2, [sp, #0x14]
 *   0x08238984  blx r3
 *   0x08238986  ldr r2, [sp, #0x14]
 *   0x08238988  movs r1, #0
 *   0x0823898a  movs r0, #2
 *   0x0823898c  b #0x8238958
 *   0x0823898e  cmp r4, #3
 *   0x08238990  bne #0x82389b8
 *   0x08238992  movs r1, #0x4c
 *   0x08238994  muls r3, r1, r3
 *   0x08238996  ldrb r1, [r5, r3]
 *   0x08238998  cmp r1, #2
 *   0x0823899a  ldr r1, [pc, #0x12c]
 *   0x0823899c  it eq
 *   0x0823899e  strb r4, [r5, r3]
 *   0x082389a0  movs r3, #0x14
 *   0x082389a2  mla r3, r3, r7, r1
 *   0x082389a6  ldr r3, [r3, #0xc]
 *   0x082389a8  cbz r3, #0x82389b2
 *   0x082389aa  mov r0, r6
 *   0x082389ac  str r2, [sp, #0x14]
 *   0x082389ae  blx r3
 *   0x082389b0  ldr r2, [sp, #0x14]
 *   0x082389b2  movs r1, #0
 *   0x082389b4  mov r0, r1
 *   0x082389b6  b #0x8238958
 *   0x082389b8  cmp r4, #0x11
 *   0x082389ba  bhi #0x8238912
 *   0x082389bc  ldr r1, [pc, #0x10c]
 *   0x082389be  lsrs r1, r4
 *   0x082389c0  lsls r1, r1, #0x1f
 *   0x082389c2  bpl #0x8238912
 *   0x082389c4  movs r1, #0x4c
 *   0x082389c6  muls r3, r1, r3
 *   0x082389c8  ldrb r1, [r5, r3]
 *   0x082389ca  cmp r1, #2
 *   0x082389cc  itt eq
 *   0x082389ce  movs r1, #1
 *   0x082389d0  strb r1, [r5, r3]
 *   0x082389d2  ldr r1, [pc, #0xf4]
 *   0x082389d4  movs r3, #0x14
 *   0x082389d6  mla r3, r3, r7, r1
 *   0x082389da  ldr r3, [r3, #4]
 *   0x082389dc  cbz r3, #0x82389e6
 *   0x082389de  mov r0, r6
 *   0x082389e0  str r2, [sp, #0x14]
 *   0x082389e2  blx r3
 *   0x082389e4  ldr r2, [sp, #0x14]
 *   0x082389e6  cmp r4, #6
 *   0x082389e8  beq #0x82389fa
 *   0x082389ea  cmp r4, #7
 *   0x082389ec  beq #0x82389fe
 *   0x082389ee  cmp r4, #0x11
 *   0x082389f0  ite eq
 *   0x082389f2  movs r0, #0x10
 *   0x082389f4  movs r0, #8
 *   0x082389f6  movs r1, #0
 *   0x082389f8  b #0x8238958
 *   0x082389fa  mov r0, r4
 *   0x082389fc  b #0x82389f6
 *   0x082389fe  movs r0, #0xa
 *   0x08238a00  b #0x82389f6
 *   0x08238a02  cmp r4, #0x11
 *   0x08238a04  bhi #0x8238a4a
 *   0x08238a06  ldr r1, [pc, #0xc4]
 *   0x08238a08  lsrs r1, r4
 *   0x08238a0a  lsls r1, r1, #0x1f
 *   0x08238a0c  bpl #0x8238a4a
 *   0x08238a0e  movs r1, #0x4c
 *   0x08238a10  muls r3, r1, r3
 *   0x08238a12  ldrb r1, [r5, r3]
 *   0x08238a14  cmp r1, #3
 *   0x08238a16  itt eq
 *   0x08238a18  movs r1, #1
 *   0x08238a1a  strb r1, [r5, r3]
 *   0x08238a1c  ldr r1, [pc, #0xa8]
 *   0x08238a1e  movs r3, #0x14
 *   0x08238a20  mla r3, r3, r7, r1
 *   0x08238a24  ldr r3, [r3, #4]
 *   0x08238a26  cbz r3, #0x8238a30
 *   0x08238a28  mov r0, r6
 *   0x08238a2a  str r2, [sp, #0x14]
 *   0x08238a2c  blx r3
 *   0x08238a2e  ldr r2, [sp, #0x14]
 *   0x08238a30  cmp r4, #6
 *   0x08238a32  beq #0x8238a42
 *   0x08238a34  cmp r4, #7
 *   0x08238a36  beq #0x8238a46
 *   0x08238a38  cmp r4, #0x11
 *   0x08238a3a  ite eq
 *   0x08238a3c  movs r0, #0x11
 *   0x08238a3e  movs r0, #9
 *   0x08238a40  b #0x82389f6
 *   0x08238a42  movs r0, #7
 *   0x08238a44  b #0x82389f6
 *   0x08238a46  movs r0, #0xb
 *   0x08238a48  b #0x82389f6
 *   0x08238a4a  sub.w r1, r4, #0xc
 *   0x08238a4e  cmp r1, #1
 *   0x08238a50  bhi #0x8238a82
 *   0x08238a52  movs r1, #0x4c
 *   0x08238a54  muls r3, r1, r3
 *   0x08238a56  ldrb r1, [r5, r3]
 *   0x08238a58  cmp r1, #3
 *   0x08238a5a  itt eq
 *   0x08238a5c  movs r1, #1
 *   0x08238a5e  strb r1, [r5, r3]
 *   0x08238a60  ldr r1, [pc, #0x64]
 *   0x08238a62  movs r3, #0x14
 *   0x08238a64  mla r3, r3, r7, r1
 *   0x08238a68  ldr r3, [r3, #4]
 *   0x08238a6a  cbz r3, #0x8238a74
 *   0x08238a6c  mov r0, r6
 *   0x08238a6e  str r2, [sp, #0x14]
 *   0x08238a70  blx r3
 *   0x08238a72  ldr r2, [sp, #0x14]
 *   0x08238a74  cmp r4, #0xc
 *   0x08238a76  mov.w r1, #0
 *   0x08238a7a  ite eq
 *   0x08238a7c  movs r0, #0xc
 *   0x08238a7e  movs r0, #0xd
 *   0x08238a80  b #0x8238958
 *   0x08238a82  sub.w r1, r4, #0xf
 *   0x08238a86  cmp r1, #1
 *   0x08238a88  bhi.w #0x8238912
 *   0x08238a8c  movs r1, #0x4c
 *   0x08238a8e  muls r3, r1, r3
 *   0x08238a90  ldrb r1, [r5, r3]
 *   0x08238a92  cmp r1, #3
 *   0x08238a94  itt eq
 *   0x08238a96  movs r1, #1
 *   0x08238a98  strb r1, [r5, r3]
 *   0x08238a9a  ldr r3, [pc, #0x2c]
 *   0x08238a9c  movs r1, #0x14
 *   0x08238a9e  mla r7, r1, r7, r3
 *   0x08238aa2  ldr r3, [r7, #4]
 *   0x08238aa4  cbz r3, #0x8238aae
 *   0x08238aa6  mov r0, r6
 *   0x08238aa8  str r2, [sp, #0x14]
 *   0x08238aaa  blx r3
 *   0x08238aac  ldr r2, [sp, #0x14]
 *   0x08238aae  cmp r4, #0xf
 *   0x08238ab0  mov.w r1, #0
 *   0x08238ab4  ite eq
 *   0x08238ab6  movs r0, #0xe
 *   0x08238ab8  movs r0, #0xf
 *   0x08238aba  b #0x8238958
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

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
uint32_t func_082388a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082388a0;
L082388a0:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r0;
    r9 = r1;
    r4 = r2;
    if (r3 == 0) goto L08238912;
L082388ae:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339200u;
    r7 = sh_lsr(r6, 0x00000008u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r6 & 0xFFu;
    *(volatile uint32_t *)((_frame + 972)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r1 = 0x0609B8D0u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x14235888u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
L082388cc:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 & 0xFFu;
    if (!fZ) goto L082388d8;
L082388d2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r2;
    goto L082388fa;
L082388d8:
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r1 + 1)));
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238918;
L082388e0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238918;
L082388e6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13));
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238918;
L082388ec:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    if (r0 == 0) goto L08238918;
L082388f0:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r2 + r5;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 68));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2 + 68)) + 4);
L082388fa:
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08238912;
L082388fe:
    { int64_t _d = (int64_t)(r9) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000008u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823898e;
L08238904:
    if ((fC && !fZ)) goto L0823891e;
L08238906:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823892e;
L0823890c:
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08238a02;
L08238912:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08238918:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x0000004Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000004Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L082388cc;
L0823891e:
    { int64_t _d = (int64_t)(r9) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x0000000Cu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238912;
L08238924:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238912;
L08238928:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08238958;
L0823892e:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238962;
L08238932:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    }
    r1 = 0x08315668u;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r7 + r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L08238954;
L0823894c:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L08238954:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08238958:
    r3 = r8;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08238962:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08238912;
L08238966:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    }
    r1 = 0x08315668u;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r7 + r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L08238988;
L08238980:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L08238988:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08238958;
L0823898e:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082389b8;
L08238992:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x08315668u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r4;
    }
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r7 + r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    if (r3 == 0) goto L082389b2;
L082389aa:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L082389b2:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    goto L08238958;
L082389b8:
    { int64_t _d = (int64_t)(r4) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000011u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08238912;
L082389bc:
    r1 = 0x000240C0u;
    r1 = sh_lsr(r1, r4);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r1, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08238912;
L082389c4:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    }
    r1 = 0x08315668u;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r7 + r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L082389e6;
L082389de:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L082389e6:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082389fa;
L082389ea:
    { int64_t _d = (int64_t)(r4) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000007u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082389fe;
L082389ee:
    { int64_t _d = (int64_t)(r4) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000011u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000010u;
    }
    if (!fZ) {
        r0 = 0x00000008u;
    }
L082389f6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08238958;
L082389fa:
    r0 = r4;
    goto L082389f6;
L082389fe:
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082389f6;
L08238a02:
    { int64_t _d = (int64_t)(r4) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000011u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08238a4a;
L08238a06:
    r1 = 0x000240C0u;
    r1 = sh_lsr(r1, r4);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r1, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08238a4a;
L08238a0e:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    }
    r1 = 0x08315668u;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r7 + r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L08238a30;
L08238a28:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L08238a30:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08238a42;
L08238a34:
    { int64_t _d = (int64_t)(r4) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000007u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08238a46;
L08238a38:
    { int64_t _d = (int64_t)(r4) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000011u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000011u;
    }
    if (!fZ) {
        r0 = 0x00000009u;
    }
    goto L082389f6;
L08238a42:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082389f6;
L08238a46:
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082389f6;
L08238a4a:
    r1 = r4 - 0x0000000Cu;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08238a82;
L08238a52:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    }
    r1 = 0x08315668u;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r7 + r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L08238a74;
L08238a6c:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L08238a74:
    { int64_t _d = (int64_t)(r4) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x0000000Cu;
    }
    if (!fZ) {
        r0 = 0x0000000Du;
    }
    goto L08238958;
L08238a82:
    r1 = r4 - 0x0000000Fu;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08238912;
L08238a8c:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    }
    r3 = 0x08315668u;
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r1 * r7 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    if (r3 == 0) goto L08238aae;
L08238aa6:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
L08238aae:
    { int64_t _d = (int64_t)(r4) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x0000000Eu;
    }
    if (!fZ) {
        r0 = 0x0000000Fu;
    }
    goto L08238958;
    return r0;
}
