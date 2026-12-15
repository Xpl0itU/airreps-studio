/*
 * func_08350ed4 — S865 CM4 image, flash 0x08350ED4, 534 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08350ed4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08350ed8  mov r5, r0
 *   0x08350eda  mov r7, r1
 *   0x08350edc  bl #0x835eb1c
 *   0x08350ee0  ldrb r1, [r0, #0xd]
 *   0x08350ee2  ldrb r6, [r0, #0xc]
 *   0x08350ee4  and r8, r1, #0xf
 *   0x08350ee8  mov r4, r0
 *   0x08350eea  and r6, r6, #3
 *   0x08350eee  mov r2, r8
 *   0x08350ef0  ubfx r1, r1, #4, #2
 *   0x08350ef4  mov r0, r5
 *   0x08350ef6  bl #0x835f188
 *   0x08350efa  cmp r6, #3
 *   0x08350efc  bne.w #0x835105a
 *   0x08350f00  ldrb.w r3, [r5, #0x40]
 *   0x08350f04  ldr r6, [pc, #0x1e4]
 *   0x08350f06  adds r3, #1
 *   0x08350f08  strb.w r3, [r5, #0x40]
 *   0x08350f0c  ldrb.w r3, [r6, #0x154]
 *   0x08350f10  cmp r3, #8
 *   0x08350f12  bne #0x8350f5c
 *   0x08350f14  ldrh r3, [r4]
 *   0x08350f16  adds r2, r4, r3
 *   0x08350f18  ldrb r3, [r4, r3]
 *   0x08350f1a  lsrs r3, r3, #1
 *   0x08350f1c  cmp r3, #0x2c
 *   0x08350f1e  beq #0x8350f2e
 *   0x08350f20  cmp r3, #0x7f
 *   0x08350f22  beq #0x8350f48
 *   0x08350f24  mov r0, r4
 *   0x08350f26  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x08350f2a  b.w #0x834714c
 *   0x08350f2e  ldr.w r3, [r6, #0x340]
 *   0x08350f32  cbz r3, #0x8350f40
 *   0x08350f34  movw r2, #0x1214
 *   0x08350f38  ldr r1, [pc, #0x1b4]
 *   0x08350f3a  ldr r0, [pc, #0x1b8]
 *   0x08350f3c  bl #0x8366848
 *   0x08350f40  str.w r4, [r6, #0x340]
 *   0x08350f44  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08350f48  ldrb r3, [r2, #1]
 *   0x08350f4a  cmp r3, #0xd
 *   0x08350f4c  bne #0x8350f24
 *   0x08350f4e  ldr.w r3, [r6, #0x340]
 *   0x08350f52  cmp r3, #0
 *   0x08350f54  beq #0x8350f40
 *   0x08350f56  movw r2, #0x121a
 *   0x08350f5a  b #0x8350f38
 *   0x08350f5c  cmp.w r8, #3
 *   0x08350f60  bne #0x8350f7a
 *   0x08350f62  ldrb r3, [r5]
 *   0x08350f64  cmp r3, #8
 *   0x08350f66  bne #0x8350fa6
 *   0x08350f68  ldr.w r3, [r6, #0x394]
 *   0x08350f6c  ldrb r0, [r3]
 *   0x08350f6e  mov r2, r4
 *   0x08350f70  movs r1, #1
 *   0x08350f72  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x08350f76  b.w #0x8362428
 *   0x08350f7a  cmp.w r8, #8
 *   0x08350f7e  beq #0x8350f62
 *   0x08350f80  mov r1, r8
 *   0x08350f82  mov r0, r5
 *   0x08350f84  bl #0x8353e5e
 *   0x08350f88  mov r7, r0
 *   0x08350f8a  cmp r0, #0
 *   0x08350f8c  bne #0x8350f62
 *   0x08350f8e  mov r0, r4
 *   0x08350f90  bl #0x834714c
 *   0x08350f94  ldr r3, [r5, #4]
 *   0x08350f96  strb r7, [r3, #0xd]
 *   0x08350f98  ldr r2, [r5, #4]
 *   0x08350f9a  ldrb r3, [r2, #0x10]
 *   0x08350f9c  clz r3, r3
 *   0x08350fa0  lsrs r3, r3, #5
 *   0x08350fa2  strb r3, [r2, #0x10]
 *   0x08350fa4  b #0x8350f44
 *   0x08350fa6  ldrb r2, [r6]
 *   0x08350fa8  cmp r2, #0xff
 *   0x08350faa  beq #0x8350fc0
 *   0x08350fac  ldrb r2, [r5, #3]
 *   0x08350fae  cmp r2, #4
 *   0x08350fb0  bne #0x8350fc0
 *   0x08350fb2  ldrb.w r2, [r6, #0x294]
 *   0x08350fb6  cmp r2, r3
 *   0x08350fb8  itt eq
 *   0x08350fba  movs r3, #1
 *   0x08350fbc  strb.w r3, [r6, #0x335]
 *   0x08350fc0  ldrb.w r3, [r6, #0x154]
 *   0x08350fc4  lsls r1, r3, #0x1b
 *   0x08350fc6  bpl #0x8351028
 *   0x08350fc8  lsls r2, r3, #0x18
 *   0x08350fca  bpl #0x8351028
 *   0x08350fcc  ands r2, r3, #0x20
 *   0x08350fd0  bne #0x8351028
 *   0x08350fd2  ldrh r3, [r4]
 *   0x08350fd4  ldrb.w r0, [r6, #0x294]
 *   0x08350fd8  ldrb r1, [r5]
 *   0x08350fda  ldrb r3, [r4, r3]
 *   0x08350fdc  cmp r0, r1
 *   0x08350fde  lsr.w r3, r3, #1
 *   0x08350fe2  bne #0x8351040
 *   0x08350fe4  cmp r3, #0x3c
 *   0x08350fe6  bne #0x8351030
 *   0x08350fe8  ldr r3, [pc, #0x10c]
 *   0x08350fea  ldrb r3, [r3]
 *   0x08350fec  cbz r3, #0x8351004
 *   0x08350fee  ldr r3, [pc, #0x10c]
 *   0x08350ff0  ldrb r3, [r3]
 *   0x08350ff2  cbz r3, #0x8351004
 *   0x08350ff4  movw r3, #0x101c
 *   0x08350ff8  ldr r3, [r6, r3]
 *   0x08350ffa  ldrh r3, [r3, #0x16]
 *   0x08350ffc  cmp r3, #0xff
 *   0x08350ffe  itt eq
 *   0x08351000  ldr r3, [r5, #4]
 *   0x08351002  strb r2, [r3, #0xe]
 *   0x08351004  mov r0, r4
 *   0x08351006  bl #0x8365380
 *   0x0835100a  ldrb.w r3, [r6, #0x274]
 *   0x0835100e  cbnz r3, #0x8351028
 *   0x08351010  movs r3, #1
 *   0x08351012  strb.w r3, [r6, #0x274]
 *   0x08351016  ldr r3, [r5, #0x68]
 *   0x08351018  str.w r3, [r6, #0x280]
 *   0x0835101c  ldr r1, [r5, #0xc]
 *   0x0835101e  ldr r0, [pc, #0xe0]
 *   0x08351020  movs r2, #0xa
 *   0x08351022  adds r1, #0x26
 *   0x08351024  bl #0x8342ba0
 *   0x08351028  ldrb r0, [r5]
 *   0x0835102a  mov r2, r4
 *   0x0835102c  movs r1, #1
 *   0x0835102e  b #0x8350f72
 *   0x08351030  cmp r3, #0x18
 *   0x08351032  bne #0x8351028
 *   0x08351034  ldrb r3, [r5, #3]
 *   0x08351036  cmp r3, #4
 *   0x08351038  bne #0x8351028
 *   0x0835103a  movs r3, #5
 *   0x0835103c  strb r3, [r5, #3]
 *   0x0835103e  b #0x8351028
 *   0x08351040  cmp r3, #0x18
 *   0x08351042  bne #0x8351028
 *   0x08351044  ldr.w r3, [r6, #0x22c]
 *   0x08351048  ldrb r3, [r3, #3]
 *   0x0835104a  lsls r3, r3, #0x1d
 *   0x0835104c  bpl #0x8351028
 *   0x0835104e  movs r3, #1
 *   0x08351050  strb.w r3, [r6, #0x2bc]
 *   0x08351054  bl #0x8365210
 *   0x08351058  b #0x8351028
 *   0x0835105a  cmp r6, #0
 *   0x0835105c  beq.w #0x8350f24
 *   0x08351060  ldrb r3, [r4, #0xc]
 *   0x08351062  ubfx r3, r3, #4, #1
 *   0x08351066  strb r3, [r5, #2]
 *   0x08351068  ldrh r2, [r4, #0xe]
 *   0x0835106a  cmp r2, #0
 *   0x0835106c  beq.w #0x8350f24
 *   0x08351070  subs r7, #0
 *   0x08351072  it ne
 *   0x08351074  movs r7, #1
 *   0x08351076  ldr.w r8, [pc, #0x74]
 *   0x0835107a  strb r7, [r4, #0xb]
 *   0x0835107c  ldrb.w r3, [r8, #0x154]
 *   0x08351080  cmp r3, #8
 *   0x08351082  bne #0x83510dc
 *   0x08351084  cmp r6, #2
 *   0x08351086  bne #0x83510c2
 *   0x08351088  ldrh r7, [r4]
 *   0x0835108a  ldrb r1, [r5]
 *   0x0835108c  add r7, r4
 *   0x0835108e  ldrh r0, [r7, #2]
 *   0x08351090  bl #0x8366908
 *   0x08351094  cbz r0, #0x83510b8
 *   0x08351096  ldrh r2, [r4, #0xe]
 *   0x08351098  mov r1, r6
 *   0x0835109a  mov r0, r7
 *   0x0835109c  bl #0x834f0bc
 *   0x083510a0  cmp r0, #0
 *   0x083510a2  beq.w #0x8350f24
 *   0x083510a6  movs r2, #0
 *   0x083510a8  mov r1, r4
 *   0x083510aa  mov r0, r5
 *   0x083510ac  bl #0x8350bb4
 *   0x083510b0  movs r3, #0
 *   0x083510b2  strb.w r3, [r8, #0x24d]
 *   0x083510b6  b #0x8350f44
 *   0x083510b8  mov r0, r4
 *   0x083510ba  bl #0x834714c
 *   0x083510be  movs r3, #1
 *   0x083510c0  b #0x83510b2
 *   0x083510c2  ldrb.w r7, [r8, #0x24d]
 *   0x083510c6  cmp r7, #0
 *   0x083510c8  bne.w #0x8350f24
 *   0x083510cc  ldrh r0, [r4]
 *   0x083510ce  mov r1, r6
 *   0x083510d0  add r0, r4
 *   0x083510d2  bl #0x834f0bc
 *   0x083510d6  cmp r0, #0
 *   0x083510d8  beq.w #0x8350f24
 *   0x083510dc  mov r1, r4
 *   0x083510de  mov r0, r5
 *   0x083510e0  movs r2, #0
 *   0x083510e2  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x083510e6  b.w #0x8350bb4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834714c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834f0bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08350bb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08353e5e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835eb1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835f188(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365210(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365380(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366908(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08350ed4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08350ed4;
L08350ed4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = r1;
    r0 = ext_0835eb1c(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r8 = (r1 & 0x0000000Fu);
    r4 = r0;
    r6 = (r6 & 0x00000003u);
    r2 = r8;
    r1 = (r1 >> 4) & 0x00000003u;
    r0 = r5;
    r0 = ext_0835f188(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835105a;
L08350f00:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    r6 = 0x04025B98u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 340));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350f5c;
L08350f14:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x0000002Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f2e;
L08350f20:
    { int64_t _d = (int64_t)(r3) - (0x0000007Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f48;
L08350f24:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_0834714c(r0, r1, r2, r3);
L08350f2e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 832));
    if (r3 == 0) goto L08350f40;
L08350f34:
    r2 = 0x1214u;
L08350f38:
    r1 = 0x08330EFDu;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L08350f40:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 832)) = (uint32_t)r4;
L08350f44:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08350f48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350f24;
L08350f4e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 832));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f40;
L08350f56:
    r2 = 0x121Au;
    goto L08350f38;
L08350f5c:
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350f7a;
L08350f62:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350fa6;
L08350f68:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 916));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08350f72:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08350f7a:
    { int64_t _d = (int64_t)(r8) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000008u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f62;
L08350f80:
    r1 = r8;
    r0 = r5;
    r0 = ext_08353e5e(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350f62;
L08350f8e:
    r0 = r4;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r3;
    goto L08350f44;
L08350fa6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350fc0;
L08350fac:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350fc0;
L08350fb2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 660));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 821)) = (uint8_t)r3;
    }
L08350fc0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 340));
    r1 = sh_lsl(r3, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08351028;
L08350fc8:
    r2 = sh_lsl(r3, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08351028;
L08350fcc:
    r2 = (r3 & 0x00000020u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351028;
L08350fd2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 660));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 >> (0x00000001u & 0xFFu);
    if (!fZ) goto L08351040;
L08350fe4:
    { int64_t _d = (int64_t)(r3) - (0x0000003Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351030;
L08350fe8:
    r3 = 0x142423F4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08351004;
L08350fee:
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08351004;
L08350ff4:
    r3 = 0x101Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    }
L08351004:
    r0 = r4;
    r0 = ext_08365380(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 628));
    if (r3 != 0) goto L08351028;
L08351010:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 628)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 640)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = 0x04025E0Du;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000026u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000026u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08342ba0(r0, r1, r2, r3);
L08351028:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08350f72;
L08351030:
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351028;
L08351034:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351028;
L0835103a:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r3;
    goto L08351028;
L08351040:
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351028;
L08351044:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 556));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08351028;
L0835104e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 700)) = (uint8_t)r3;
    r0 = ext_08365210(r0, r1, r2, r3);
    goto L08351028;
L0835105a:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f24;
L08351060:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = (r3 >> 4) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f24;
L08351070:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000001u;
    }
    r8 = 0x04025B98u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r7;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 340));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083510dc;
L08351084:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083510c2;
L08351088:
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r7 = r7 + r4;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r0 = ext_08366908(r0, r1, r2, r3);
    if (r0 == 0) goto L083510b8;
L08351096:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r1 = r6;
    r0 = r7;
    r0 = ext_0834f0bc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f24;
L083510a6:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5;
    r0 = ext_08350bb4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083510b2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 589)) = (uint8_t)r3;
    goto L08350f44;
L083510b8:
    r0 = r4;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083510b2;
L083510c2:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 589));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350f24;
L083510cc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r6;
    r0 = r0 + r4;
    r0 = ext_0834f0bc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350f24;
L083510dc:
    r1 = r4;
    r0 = r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08350bb4(r0, r1, r2, r3);
    return r0;
}
