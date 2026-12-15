/*
 * func_0828fb28 — S865 CM4 image, flash 0x0828FB28, 784 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828fb28  push {r4, r5, r6, lr}
 *   0x0828fb2a  ldrb.w r3, [r0, #0x2b]
 *   0x0828fb2e  sub sp, #0x38
 *   0x0828fb30  strd r1, r3, [sp, #4]
 *   0x0828fb34  str r0, [sp]
 *   0x0828fb36  mov r6, r2
 *   0x0828fb38  ldrb r3, [r2, #4]
 *   0x0828fb3a  mov r5, r0
 *   0x0828fb3c  mov r4, r1
 *   0x0828fb3e  ldr r0, [pc, #0x2e0]
 *   0x0828fb40  ldr r1, [pc, #0x2e0]
 *   0x0828fb42  movs r2, #4
 *   0x0828fb44  bl #0x81fc310
 *   0x0828fb48  ldrb r0, [r6, #4]
 *   0x0828fb4a  cmp r0, #0xc
 *   0x0828fb4c  bhi #0x828fb78
 *   0x0828fb4e  cmp r0, #0
 *   0x0828fb50  beq.w #0x828fd36
 *   0x0828fb54  subs r4, r0, #1
 *   0x0828fb56  cmp r4, #0xb
 *   0x0828fb58  bhi.w #0x828fd36
 *   0x0828fb5c  tbh [pc, r4, lsl #1]
 *   0x0828fb78  cmp r0, #0x2a
 *   0x0828fb7a  beq.w #0x828fd48
 *   0x0828fb7e  cmp r0, #0x33
 *   0x0828fb80  bne.w #0x828fd36
 *   0x0828fb84  ldrb.w r2, [r5, #0x2a]
 *   0x0828fb88  ldrb.w r3, [r5, #0x29]
 *   0x0828fb8c  cmp r2, #3
 *   0x0828fb8e  bne #0x828fbe0
 *   0x0828fb90  cmp r3, #2
 *   0x0828fb92  bhi #0x828fbe0
 *   0x0828fb94  movs r2, #0x28
 *   0x0828fb96  movs r1, #0
 *   0x0828fb98  add r0, sp, #0x10
 *   0x0828fb9a  bl #0x82665c0
 *   0x0828fb9e  cmp r5, r4
 *   0x0828fba0  bne.w #0x828fd36
 *   0x0828fba4  ldrb.w r3, [r5, #0x8e]
 *   0x0828fba8  cmp r3, #1
 *   0x0828fbaa  beq.w #0x828fd36
 *   0x0828fbae  movs r3, #0x11
 *   0x0828fbb0  strb.w r3, [sp, #0x14]
 *   0x0828fbb4  uxth r0, r5
 *   0x0828fbb6  ldr r3, [r6]
 *   0x0828fbb8  str r3, [sp, #0x10]
 *   0x0828fbba  orr r0, r0, #0x3c000000
 *   0x0828fbbe  movs r3, #0
 *   0x0828fbc0  str r3, [sp, #0x18]
 *   0x0828fbc2  bl #0x8282b50
 *   0x0828fbc6  add.w r0, r5, #0x60
 *   0x0828fbca  uxth r0, r0
 *   0x0828fbcc  orr r0, r0, #0x3c000000
 *   0x0828fbd0  bl #0x8282b50
 *   0x0828fbd4  add r1, sp, #0x10
 *   0x0828fbd6  mov r0, r5
 *   0x0828fbd8  bl #0x828de10
 *   0x0828fbdc  mov r4, r0
 *   0x0828fbde  b #0x828fc22
 *   0x0828fbe0  subs r2, r3, #3
 *   0x0828fbe2  cmp r2, #1
 *   0x0828fbe4  bhi #0x828fc42
 *   0x0828fbe6  movs r2, #0x28
 *   0x0828fbe8  movs r1, #0
 *   0x0828fbea  add r0, sp, #0x10
 *   0x0828fbec  bl #0x82665c0
 *   0x0828fbf0  cmp r5, r4
 *   0x0828fbf2  bne #0x828fc28
 *   0x0828fbf4  uxth r0, r5
 *   0x0828fbf6  orr r0, r0, #0x3c000000
 *   0x0828fbfa  bl #0x8282b50
 *   0x0828fbfe  ldrb.w r6, [r5, #0x89]
 *   0x0828fc02  movs r4, #0
 *   0x0828fc04  str r4, [r5, #0x24]
 *   0x0828fc06  cbnz r6, #0x828fc22
 *   0x0828fc08  movs r3, #3
 *   0x0828fc0a  add r1, sp, #0x10
 *   0x0828fc0c  mov r0, r5
 *   0x0828fc0e  strb.w r3, [sp, #0x14]
 *   0x0828fc12  str r6, [sp, #0x10]
 *   0x0828fc14  bl #0x828de10
 *   0x0828fc18  strb.w r6, [r5, #0x29]
 *   0x0828fc1c  mov r4, r0
 *   0x0828fc1e  strb.w r6, [r5, #0x2a]
 *   0x0828fc22  mov r0, r4
 *   0x0828fc24  add sp, #0x38
 *   0x0828fc26  pop {r4, r5, r6, pc}
 *   0x0828fc28  movs r4, #0
 *   0x0828fc2a  movs r3, #1
 *   0x0828fc2c  strb.w r4, [r5, #0x89]
 *   0x0828fc30  str.w r4, [r5, #0x84]
 *   0x0828fc34  strb.w r3, [r5, #0x29]
 *   0x0828fc38  strh r3, [r5, #0x2a]
 *   0x0828fc3a  mov r0, r5
 *   0x0828fc3c  bl #0x828ea54
 *   0x0828fc40  b #0x828fc22
 *   0x0828fc42  cmp r3, #5
 *   0x0828fc44  bne #0x828fca6
 *   0x0828fc46  add.w r6, r5, #0x60
 *   0x0828fc4a  cmp r4, r6
 *   0x0828fc4c  bne #0x828fc86
 *   0x0828fc4e  ldrb.w r4, [r5, #0x2b]
 *   0x0828fc52  movs r3, #1
 *   0x0828fc54  cmp r4, #0xf
 *   0x0828fc56  strb.w r3, [r5, #0x29]
 *   0x0828fc5a  mov.w r0, #0
 *   0x0828fc5e  bne #0x828fc74
 *   0x0828fc60  movs r3, #0xe
 *   0x0828fc62  strb.w r3, [r5, #0x2b]
 *   0x0828fc66  strb.w r0, [r5, #0x89]
 *   0x0828fc6a  mov r0, r5
 *   0x0828fc6c  bl #0x8279f7c
 *   0x0828fc70  mov r4, r0
 *   0x0828fc72  b #0x828fc3a
 *   0x0828fc74  cmp r4, #0
 *   0x0828fc76  bne #0x828fc70
 *   0x0828fc78  ldrb.w r3, [r5, #0x40]
 *   0x0828fc7c  orr r3, r3, #0x80
 *   0x0828fc80  strb.w r3, [r5, #0x40]
 *   0x0828fc84  b #0x828fc3a
 *   0x0828fc86  movs r2, #0x28
 *   0x0828fc88  movs r1, #0
 *   0x0828fc8a  add r0, sp, #0x10
 *   0x0828fc8c  bl #0x82665c0
 *   0x0828fc90  mov r0, r6
 *   0x0828fc92  bl #0x8279f7c
 *   0x0828fc96  movs r3, #0
 *   0x0828fc98  strb.w r3, [r5, #0x29]
 *   0x0828fc9c  str r3, [sp, #0x10]
 *   0x0828fc9e  movs r3, #3
 *   0x0828fca0  strb.w r3, [sp, #0x14]
 *   0x0828fca4  b #0x828fbd4
 *   0x0828fca6  cmp r3, #6
 *   0x0828fca8  ldrb.w r6, [r5, #0x2b]
 *   0x0828fcac  bne #0x828fcfa
 *   0x0828fcae  movs r2, #0x28
 *   0x0828fcb0  movs r1, #0
 *   0x0828fcb2  add r0, sp, #0x10
 *   0x0828fcb4  bl #0x82665c0
 *   0x0828fcb8  ldr.w r0, [r5, #0x84]
 *   0x0828fcbc  cbz r0, #0x828fcea
 *   0x0828fcbe  cmp r6, #0xf
 *   0x0828fcc0  ite eq
 *   0x0828fcc2  movs r3, #0x13
 *   0x0828fcc4  movs r3, #3
 *   0x0828fcc6  strb.w r3, [sp, #0x14]
 *   0x0828fcca  cmp r5, r4
 *   0x0828fccc  mov.w r3, #0
 *   0x0828fcd0  str r3, [sp, #0x10]
 *   0x0828fcd2  beq #0x828fce6
 *   0x0828fcd4  movs r2, #1
 *   0x0828fcd6  strb.w r2, [r5, #0x29]
 *   0x0828fcda  movs r2, #0xe
 *   0x0828fcdc  strb.w r2, [r5, #0x2b]
 *   0x0828fce0  str.w r3, [r5, #0x84]
 *   0x0828fce4  b #0x828fc6a
 *   0x0828fce6  str r3, [r5, #0x24]
 *   0x0828fce8  b #0x828fbd4
 *   0x0828fcea  cmp r6, #0xe
 *   0x0828fcec  bne #0x828fd36
 *   0x0828fcee  movs r3, #0x13
 *   0x0828fcf0  strb.w r3, [sp, #0x14]
 *   0x0828fcf4  ldr r3, [pc, #0x130]
 *   0x0828fcf6  str r3, [sp, #0x10]
 *   0x0828fcf8  b #0x828fbd4
 *   0x0828fcfa  cmp r3, #2
 *   0x0828fcfc  bhi #0x828fd26
 *   0x0828fcfe  movs r2, #0x24
 *   0x0828fd00  movs r1, #0
 *   0x0828fd02  add r0, sp, #0x14
 *   0x0828fd04  bl #0x82665c0
 *   0x0828fd08  movs r3, #0
 *   0x0828fd0a  cmp r6, #0xe
 *   0x0828fd0c  str r3, [sp, #0x10]
 *   0x0828fd0e  ite eq
 *   0x0828fd10  movs r3, #0x13
 *   0x0828fd12  movs r3, #3
 *   0x0828fd14  cmp r5, r4
 *   0x0828fd16  strb.w r3, [sp, #0x14]
 *   0x0828fd1a  beq.w #0x828fbd4
 *   0x0828fd1e  mov r0, r5
 *   0x0828fd20  bl #0x828ea54
 *   0x0828fd24  b #0x828fbd4
 *   0x0828fd26  strd r5, r6, [sp]
 *   0x0828fd2a  ldr r1, [pc, #0x100]
 *   0x0828fd2c  ldr r0, [pc, #0xf0]
 *   0x0828fd2e  movs r3, #0x33
 *   0x0828fd30  movs r2, #3
 *   0x0828fd32  bl #0x81fc310
 *   0x0828fd36  movs r4, #0
 *   0x0828fd38  b #0x828fc22
 *   0x0828fd3a  movs r3, #0
 *   0x0828fd3c  mov r2, r3
 *   0x0828fd3e  movs r1, #0xa
 *   0x0828fd40  mov r0, r5
 *   0x0828fd42  bl #0x828f75c
 *   0x0828fd46  b #0x828fbdc
 *   0x0828fd48  ldrb.w r3, [r5, #0x2b]
 *   0x0828fd4c  cmp r3, #0xa
 *   0x0828fd4e  bne #0x828fd36
 *   0x0828fd50  ldr r4, [r6]
 *   0x0828fd52  cmp r4, #0
 *   0x0828fd54  bne #0x828fd36
 *   0x0828fd56  movs r2, #0x24
 *   0x0828fd58  mov r1, r4
 *   0x0828fd5a  add r0, sp, #0x14
 *   0x0828fd5c  bl #0x82665c0
 *   0x0828fd60  movs r3, #6
 *   0x0828fd62  strb.w r3, [r5, #0x29]
 *   0x0828fd66  ldr.w r3, [r5, #0x84]
 *   0x0828fd6a  strb.w r4, [r5, #0x2a]
 *   0x0828fd6e  cmp r3, #0
 *   0x0828fd70  ite ne
 *   0x0828fd72  movs r3, #0xf
 *   0x0828fd74  movs r3, #0xe
 *   0x0828fd76  strb.w r3, [r5, #0x2b]
 *   0x0828fd7a  add r1, sp, #0x10
 *   0x0828fd7c  movs r3, #0x16
 *   0x0828fd7e  mov r0, r5
 *   0x0828fd80  strb.w r3, [sp, #0x14]
 *   0x0828fd84  str r4, [sp, #0x10]
 *   0x0828fd86  bl #0x828de10
 *   0x0828fd8a  ldr.w r3, [r5, #0x84]
 *   0x0828fd8e  cbz r3, #0x828fda0
 *   0x0828fd90  movs r3, #3
 *   0x0828fd92  strb.w r3, [r5, #0x89]
 *   0x0828fd96  add.w r0, r5, #0x60
 *   0x0828fd9a  bl #0x8279f7c
 *   0x0828fd9e  b #0x828fbdc
 *   0x0828fda0  mov r0, r5
 *   0x0828fda2  b #0x828fd9a
 *   0x0828fda4  ldr r3, [pc, #0x88]
 *   0x0828fda6  ldr r3, [r3, #4]
 *   0x0828fda8  str r3, [sp, #0x10]
 *   0x0828fdaa  movs r2, #0
 *   0x0828fdac  add r3, sp, #0x10
 *   0x0828fdae  movs r1, #1
 *   0x0828fdb0  b #0x828fd40
 *   0x0828fdb2  ldr r3, [pc, #0x7c]
 *   0x0828fdb4  ldr r1, [r6, #8]
 *   0x0828fdb6  ldr r0, [r3, #4]
 *   0x0828fdb8  bl #0x828e73a
 *   0x0828fdbc  ldrb.w r3, [r5, #0x2b]
 *   0x0828fdc0  ldr r1, [pc, #0x70]
 *   0x0828fdc2  str r0, [sp, #0x10]
 *   0x0828fdc4  movs r2, #2
 *   0x0828fdc6  str r3, [sp]
 *   0x0828fdc8  ldr r0, [pc, #0x54]
 *   0x0828fdca  mov r3, r5
 *   0x0828fdcc  bl #0x81fc310
 *   0x0828fdd0  ldr r3, [sp, #0x10]
 *   0x0828fdd2  cmp r3, #0
 *   0x0828fdd4  ldrb r3, [r6, #4]
 *   0x0828fdd6  ite ne
 *   0x0828fdd8  movs r2, #0
 *   0x0828fdda  movs r2, #0x12
 *   0x0828fddc  cmp r3, #0xc
 *   0x0828fdde  it ne
 *   0x0828fde0  movs r1, #2
 *   0x0828fde2  add r3, sp, #0x10
 *   0x0828fde4  it eq
 *   0x0828fde6  movs r1, #0xc
 *   0x0828fde8  b #0x828fd40
 *   0x0828fdea  movs r2, #0
 *   0x0828fdec  strb.w r2, [sp, #0x10]
 *   0x0828fdf0  str r2, [sp, #0x14]
 *   0x0828fdf2  add r3, sp, #0x10
 *   0x0828fdf4  movs r1, #0xb
 *   0x0828fdf6  b #0x828fd40
 *   0x0828fdf8  ldr r3, [r6, #8]
 *   0x0828fdfa  ldrb.w r1, [r5, #0x2c]
 *   0x0828fdfe  and r3, r3, #0xf
 *   0x0828fe02  cmp.w r3, r1, lsr #4
 *   0x0828fe06  mov.w r2, #0
 *   0x0828fe0a  it eq
 *   0x0828fe0c  add.w r3, r5, #0x44
 *   0x0828fe10  str r2, [sp, #0x10]
 *   0x0828fe12  mov.w r1, #4
 *   0x0828fe16  ite eq
 *   0x0828fe18  str r3, [sp, #0x10]
 *   0x0828fe1a  movs r2, #0x12
 *   0x0828fe1c  add r3, sp, #0x10
 *   0x0828fe1e  b #0x828fd40
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828de10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e73a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ea54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f75c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0828fb28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828fb28;
L0828fb28:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 43));
    *(volatile uint32_t *)((_frame + 956)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r6 = r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r5 = r0;
    r4 = r1;
    r0 = 0x0830F7D5u;
    r1 = 0x060355B1u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r0) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Cu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828fb78;
L0828fb4e:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828fd36;
L0828fb54:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828fd36;
L0828fb5c:
    switch (r4) {
    case 0: goto L0828fda4;
    case 1: goto L0828fdb2;
    case 2: goto L0828fd36;
    case 3: goto L0828fdf8;
    case 4: goto L0828fd36;
    case 5: goto L0828fd36;
    case 6: goto L0828fd36;
    case 7: goto L0828fd36;
    case 8: goto L0828fd36;
    case 9: goto L0828fd3a;
    case 10: goto L0828fdea;
    case 11: goto L0828fdb2;
    default: return r0; }
L0828fb78:
    { int64_t _d = (int64_t)(r0) - (0x0000002Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000002Au)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828fd48;
L0828fb7e:
    { int64_t _d = (int64_t)(r0) - (0x00000033u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000033u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fd36;
L0828fb84:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 42));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fbe0;
L0828fb90:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828fbe0;
L0828fb94:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fd36;
L0828fba4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 142));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828fd36;
L0828fbae:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r0 = r5 & 0xFFFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = (r0 | 0x3C000000u);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r0 = r5 + 0x00000060u;
    r0 = r0 & 0xFFFFu;
    r0 = (r0 | 0x3C000000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
L0828fbd4:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = r5;
    r0 = ext_0828de10(r0, r1, r2, r3);
L0828fbdc:
    r4 = r0;
    goto L0828fc22;
L0828fbe0:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828fc42;
L0828fbe6:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fc28;
L0828fbf4:
    r0 = r5 & 0xFFFFu;
    r0 = (r0 | 0x3C000000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 137));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r4;
    if (r6 != 0) goto L0828fc22;
L0828fc08:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = r5;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r0 = ext_0828de10(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r6;
    r4 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 42)) = (uint8_t)r6;
L0828fc22:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828fc28:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 137)) = (uint8_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 132)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 42)) = (uint16_t)r3;
L0828fc3a:
    r0 = r5;
    r0 = ext_0828ea54(r0, r1, r2, r3);
    goto L0828fc22;
L0828fc42:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fca6;
L0828fc46:
    r6 = r5 + 0x00000060u;
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fc86;
L0828fc4e:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r3;
    r0 = 0x00000000u;
    if (!fZ) goto L0828fc74;
L0828fc60:
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 137)) = (uint8_t)r0;
L0828fc6a:
    r0 = r5;
    r0 = ext_08279f7c(r0, r1, r2, r3);
L0828fc70:
    r4 = r0;
    goto L0828fc3a;
L0828fc74:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fc70;
L0828fc78:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    r3 = (r3 | 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint8_t)r3;
    goto L0828fc3a;
L0828fc86:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08279f7c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    goto L0828fbd4;
L0828fca6:
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    if (!fZ) goto L0828fcfa;
L0828fcae:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 132));
    if (r0 == 0) goto L0828fcea;
L0828fcbe:
    { int64_t _d = (int64_t)(r6) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Fu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000013u;
    }
    if (!fZ) {
        r3 = 0x00000003u;
    }
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    if (fZ) goto L0828fce6;
L0828fcd4:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r2;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 132)) = (uint32_t)r3;
    goto L0828fc6a;
L0828fce6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r3;
    goto L0828fbd4;
L0828fcea:
    { int64_t _d = (int64_t)(r6) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fd36;
L0828fcee:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    goto L0828fbd4;
L0828fcfa:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828fd26;
L0828fcfe:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000013u;
    }
    if (!fZ) {
        r3 = 0x00000003u;
    }
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    if (fZ) goto L0828fbd4;
L0828fd1e:
    r0 = r5;
    r0 = ext_0828ea54(r0, r1, r2, r3);
    goto L0828fbd4;
L0828fd26:
    *(volatile uint32_t *)((_frame + 952)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r6;
    r1 = 0x06035542u;
    r0 = 0x0830F7D5u;
    r3 = 0x00000033u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0828fd36:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828fc22;
L0828fd3a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828fd40:
    r0 = r5;
    r0 = ext_0828f75c(r0, r1, r2, r3);
    goto L0828fbdc;
L0828fd48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fd36;
L0828fd50:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828fd36;
L0828fd56:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 132));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 42)) = (uint8_t)r4;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x0000000Fu;
    }
    if (fZ) {
        r3 = 0x0000000Eu;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r3 = 0x00000016u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r4;
    r0 = ext_0828de10(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 132));
    if (r3 == 0) goto L0828fda0;
L0828fd90:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 137)) = (uint8_t)r3;
    r0 = r5 + 0x00000060u;
L0828fd9a:
    r0 = ext_08279f7c(r0, r1, r2, r3);
    goto L0828fbdc;
L0828fda0:
    r0 = r5;
    goto L0828fd9a;
L0828fda4:
    r3 = 0x14241904u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828fd40;
L0828fdb2:
    r3 = 0x14241904u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0828e73a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    r1 = 0x060354D9u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r0 = 0x0830F7D5u;
    r3 = r5;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        r2 = 0x00000012u;
    }
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000002u;
    }
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x0000000Cu;
    }
    goto L0828fd40;
L0828fdea:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r2;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828fd40;
L0828fdf8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    r3 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (sh_lsr(r1, 4u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsr(r1, 4u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r5 + 0x00000044u;
    }
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r1 = 0x00000004u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    }
    if (!fZ) {
        r2 = 0x00000012u;
    }
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    goto L0828fd40;
    return r0;
}
