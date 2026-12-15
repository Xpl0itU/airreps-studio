/*
 * func_081d8f20 — S865 CM4 image, flash 0x081D8F20, 592 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081d8f20  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081d8f24  mov r4, r3
 *   0x081d8f26  ldr r3, [pc, #0x248]
 *   0x081d8f28  mov fp, r2
 *   0x081d8f2a  ldrb r2, [r3, #1]
 *   0x081d8f2c  sub.w sp, sp, #0x20c
 *   0x081d8f30  ldrd r6, sl, [sp, #0x234]
 *   0x081d8f34  mov r8, r0
 *   0x081d8f36  mov r5, r1
 *   0x081d8f38  mov sb, r3
 *   0x081d8f3a  cbnz r2, #0x81d8f48
 *   0x081d8f3c  cmp.w sl, #2
 *   0x081d8f40  itt eq
 *   0x081d8f42  movs r3, #3
 *   0x081d8f44  strb.w r3, [sb, #1]
 *   0x081d8f48  mov r0, r8
 *   0x081d8f4a  bl #0x81d7694
 *   0x081d8f4e  strd r5, r6, [sp]
 *   0x081d8f52  mov r3, r0
 *   0x081d8f54  ldr r1, [pc, #0x21c]
 *   0x081d8f56  mov r7, r0
 *   0x081d8f58  movs r2, #3
 *   0x081d8f5a  ldr r0, [pc, #0x21c]
 *   0x081d8f5c  bl #0x8309260
 *   0x081d8f60  ldr r3, [pc, #0x218]
 *   0x081d8f62  ldrsb.w r3, [r3]
 *   0x081d8f66  cbz r3, #0x81d8f7e
 *   0x081d8f68  ldr r0, [pc, #0x20c]
 *   0x081d8f6a  ldr r1, [pc, #0x214]
 *   0x081d8f6c  movs r2, #1
 *   0x081d8f6e  bl #0x8309260
 *   0x081d8f72  mov.w r0, #-1
 *   0x081d8f76  add.w sp, sp, #0x20c
 *   0x081d8f7a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081d8f7e  mov r1, r3
 *   0x081d8f80  mov.w r2, #0x1f8
 *   0x081d8f84  add r0, sp, #0x10
 *   0x081d8f86  str r3, [sp, #0xc]
 *   0x081d8f88  bl #0x82665c0
 *   0x081d8f8c  ldr r3, [sp, #0xc]
 *   0x081d8f8e  str.w fp, [sp, #0x68]
 *   0x081d8f92  strd r3, r3, [sp, #0x10]
 *   0x081d8f96  movs r3, #0x11
 *   0x081d8f98  strb.w r3, [sp, #0x1c]
 *   0x081d8f9c  ldr r3, [sp, #0x230]
 *   0x081d8f9e  str r3, [sp, #0xf0]
 *   0x081d8fa0  movs r3, #5
 *   0x081d8fa2  strb.w r3, [sp, #0x99]
 *   0x081d8fa6  movw r3, #0x505
 *   0x081d8faa  strh.w r3, [sp, #0x9a]
 *   0x081d8fae  strh.w r3, [sp, #0x9c]
 *   0x081d8fb2  ldrb.w r3, [sb, #0x6d]
 *   0x081d8fb6  strb.w r3, [sp, #0x9e]
 *   0x081d8fba  movs r3, #0xf
 *   0x081d8fbc  strb.w r3, [sp, #0xaa]
 *   0x081d8fc0  bics r3, r4, #2
 *   0x081d8fc4  bne #0x81d8fca
 *   0x081d8fc6  str r3, [sp, #0xe8]
 *   0x081d8fc8  b #0x81d8fce
 *   0x081d8fca  cmp r3, #1
 *   0x081d8fcc  beq #0x81d8fc6
 *   0x081d8fce  cmp r4, #1
 *   0x081d8fd0  bhi #0x81d8fee
 *   0x081d8fd2  movs r3, #0
 *   0x081d8fd4  strb.w r3, [sp, #0xec]
 *   0x081d8fd8  movs r3, #0
 *   0x081d8fda  cmp r5, #0x30
 *   0x081d8fdc  strb.w r3, [sp, #0xa2]
 *   0x081d8fe0  bne #0x81d901a
 *   0x081d8fe2  cbz r4, #0x81d9008
 *   0x081d8fe4  cmp r4, #1
 *   0x081d8fe6  bne #0x81d8ff8
 *   0x081d8fe8  strb.w r4, [sp, #0xa2]
 *   0x081d8fec  b #0x81d9008
 *   0x081d8fee  subs r3, r4, #2
 *   0x081d8ff0  cmp r3, #1
 *   0x081d8ff2  bhi #0x81d8fd8
 *   0x081d8ff4  movs r3, #1
 *   0x081d8ff6  b #0x81d8fd4
 *   0x081d8ff8  cmp r4, #2
 *   0x081d8ffa  beq #0x81d8fe8
 *   0x081d8ffc  cmp r4, #3
 *   0x081d8ffe  beq #0x81d8fe8
 *   0x081d9000  cmp r4, #4
 *   0x081d9002  beq #0x81d8fe8
 *   0x081d9004  cmp r4, #5
 *   0x081d9006  beq #0x81d8fe8
 *   0x081d9008  ldrb.w r3, [sp, #0xa2]
 *   0x081d900c  str r3, [sp]
 *   0x081d900e  ldr r1, [pc, #0x174]
 *   0x081d9010  ldr r0, [pc, #0x164]
 *   0x081d9012  mov r3, r4
 *   0x081d9014  movs r2, #2
 *   0x081d9016  bl #0x8309260
 *   0x081d901a  cmp.w r5, #0x1000
 *   0x081d901e  str r5, [sp, #0x20]
 *   0x081d9020  str r7, [sp, #0xd4]
 *   0x081d9022  bne #0x81d90e0
 *   0x081d9024  cmp.w r8, #8
 *   0x081d9028  ite ls
 *   0x081d902a  movs r3, #1
 *   0x081d902c  movs r3, #0
 *   0x081d902e  str r3, [sp, #0xd0]
 *   0x081d9030  movs r3, #0
 *   0x081d9032  str r3, [sp, #0x154]
 *   0x081d9034  ldrb.w r0, [sp, #0x1c]
 *   0x081d9038  str r6, [sp, #0x114]
 *   0x081d903a  movs r3, #0xa
 *   0x081d903c  str.w fp, [sp, #0x15c]
 *   0x081d9040  str r3, [sp, #0x1c0]
 *   0x081d9042  str r7, [sp, #0x1cc]
 *   0x081d9044  bl #0x822ad20
 *   0x081d9048  cmp r0, #0
 *   0x081d904a  bne #0x81d90ee
 *   0x081d904c  str r7, [sp, #0x1c8]
 *   0x081d904e  movs r2, #1
 *   0x081d9050  strb.w r2, [sp, #0x1d9]
 *   0x081d9054  ldr r2, [sp, #0x20]
 *   0x081d9056  ldr r3, [sp, #0x1c8]
 *   0x081d9058  str r3, [sp, #0xd4]
 *   0x081d905a  lsls r7, r2, #0x13
 *   0x081d905c  bpl #0x81d9066
 *   0x081d905e  ldr r2, [sp, #0x68]
 *   0x081d9060  lsls r4, r2, #0x1f
 *   0x081d9062  bpl #0x81d90fa
 *   0x081d9064  str r3, [sp, #0xb0]
 *   0x081d9066  ldr r2, [sp, #0x114]
 *   0x081d9068  ands r2, r2, #0x1000
 *   0x081d906c  beq #0x81d912a
 *   0x081d906e  cmp.w r8, #8
 *   0x081d9072  ite ls
 *   0x081d9074  movs r2, #1
 *   0x081d9076  movs r2, #0
 *   0x081d9078  str r2, [sp, #0x1c4]
 *   0x081d907a  ldr r2, [sp, #0x15c]
 *   0x081d907c  lsls r4, r2, #0x1f
 *   0x081d907e  bpl #0x81d9112
 *   0x081d9080  str r3, [sp, #0x1a4]
 *   0x081d9082  orrs r6, r5
 *   0x081d9084  and r6, r6, #0x1000
 *   0x081d9088  and r5, r5, #0x2000
 *   0x081d908c  orrs.w r3, r6, r5
 *   0x081d9090  str.w sl, [sp, #0x1e4]
 *   0x081d9094  beq #0x81d90b0
 *   0x081d9096  ldr r0, [sp, #0x68]
 *   0x081d9098  cmp r0, #1
 *   0x081d909a  bne #0x81d912e
 *   0x081d909c  movs r3, #0
 *   0x081d909e  movs r2, #2
 *   0x081d90a0  mov r1, r3
 *   0x081d90a2  bl #0x81d8aa8
 *   0x081d90a6  ldr r1, [pc, #0xe0]
 *   0x081d90a8  movs r2, #0
 *   0x081d90aa  ldr r0, [pc, #0xcc]
 *   0x081d90ac  bl #0x8309260
 *   0x081d90b0  movs r2, #8
 *   0x081d90b2  mov.w r1, #0x1f8
 *   0x081d90b6  add r0, sp, #0x10
 *   0x081d90b8  bl #0x81d96b0
 *   0x081d90bc  movs r2, #1
 *   0x081d90be  mov r4, r0
 *   0x081d90c0  add r1, sp, #0x10
 *   0x081d90c2  movs r0, #0x11
 *   0x081d90c4  bl #0x82263f0
 *   0x081d90c8  movs r3, #1
 *   0x081d90ca  mov r2, r4
 *   0x081d90cc  movw r0, #0x806
 *   0x081d90d0  movs r1, #0
 *   0x081d90d2  bl #0x81d9428
 *   0x081d90d6  ldr r3, [pc, #0xa4]
 *   0x081d90d8  movs r2, #2
 *   0x081d90da  strb r2, [r3]
 *   0x081d90dc  movs r0, #0
 *   0x081d90de  b #0x81d8f76
 *   0x081d90e0  tst.w r5, #0xc
 *   0x081d90e4  ite ne
 *   0x081d90e6  mov.w r3, #0x106
 *   0x081d90ea  movs r3, #0xe
 *   0x081d90ec  b #0x81d902e
 *   0x081d90ee  ldrb.w r0, [sp, #0x1c]
 *   0x081d90f2  bl #0x822ad20
 *   0x081d90f6  str r0, [sp, #0x1c8]
 *   0x081d90f8  b #0x81d904e
 *   0x081d90fa  lsls r0, r2, #0x1e
 *   0x081d90fc  bpl #0x81d9102
 *   0x081d90fe  str r3, [sp, #0xb4]
 *   0x081d9100  b #0x81d9066
 *   0x081d9102  lsls r1, r2, #0x1d
 *   0x081d9104  bpl #0x81d910a
 *   0x081d9106  str r3, [sp, #0xb8]
 *   0x081d9108  b #0x81d9066
 *   0x081d910a  lsls r7, r2, #0x1c
 *   0x081d910c  it mi
 *   0x081d910e  str r3, [sp, #0xbc]
 *   0x081d9110  b #0x81d9066
 *   0x081d9112  lsls r0, r2, #0x1e
 *   0x081d9114  bpl #0x81d911a
 *   0x081d9116  str r3, [sp, #0x1a8]
 *   0x081d9118  b #0x81d9082
 *   0x081d911a  lsls r1, r2, #0x1d
 *   0x081d911c  bpl #0x81d9122
 *   0x081d911e  str r3, [sp, #0x1ac]
 *   0x081d9120  b #0x81d9082
 *   0x081d9122  lsls r2, r2, #0x1c
 *   0x081d9124  bpl #0x81d9082
 *   0x081d9126  str r3, [sp, #0x1b0]
 *   0x081d9128  b #0x81d9082
 *   0x081d912a  str r2, [sp, #0x1c4]
 *   0x081d912c  b #0x81d9082
 *   0x081d912e  cmp r0, #2
 *   0x081d9130  bne #0x81d9144
 *   0x081d9132  movs r1, #1
 *   0x081d9134  mov r2, r0
 *   0x081d9136  movs r3, #0
 *   0x081d9138  mov r0, r1
 *   0x081d913a  bl #0x81d8aa8
 *   0x081d913e  ldr r1, [pc, #0x4c]
 *   0x081d9140  movs r2, #0
 *   0x081d9142  b #0x81d90aa
 *   0x081d9144  cmp r0, #4
 *   0x081d9146  bne #0x81d915a
 *   0x081d9148  movs r2, #2
 *   0x081d914a  mov r1, r2
 *   0x081d914c  movs r3, #0
 *   0x081d914e  movs r0, #1
 *   0x081d9150  bl #0x81d8aa8
 *   0x081d9154  ldr r1, [pc, #0x38]
 *   0x081d9156  movs r2, #0
 *   0x081d9158  b #0x81d90aa
 *   0x081d915a  cmp r0, #8
 *   0x081d915c  bne #0x81d90b0
 *   0x081d915e  movs r2, #2
 *   0x081d9160  movs r1, #3
 *   0x081d9162  movs r3, #0
 *   0x081d9164  movs r0, #1
 *   0x081d9166  bl #0x81d8aa8
 *   0x081d916a  ldr r1, [pc, #0x28]
 *   0x081d916c  movs r2, #0
 *   0x081d916e  b #0x81d90aa
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7694(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d8aa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d96b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082263f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822ad20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081d8f20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d8f20;
L081d8f20:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r3;
    r3 = 0x1420A09Cu;
    r11 = r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r6 = *(volatile uint32_t *)((_frame + 1028));
    r10 = *(volatile uint32_t *)((uint8_t *)((_frame + 1028)) + 4);
    r8 = r0;
    r5 = r1;
    r9 = r3;
    if (r2 != 0) goto L081d8f48;
L081d8f3c:
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000003u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1)) = (uint8_t)r3;
    }
L081d8f48:
    r0 = r8;
    r0 = ext_081d7694(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 464)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 464)) + 4) = r6;
    r3 = r0;
    r1 = 0x0600D747u;
    r7 = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1420A14Cu;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3)));
    if (r3 == 0) goto L081d8f7e;
L081d8f68:
    r0 = 0x08339318u;
    r1 = 0x0600D7C0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L081d8f76:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d8f7e:
    r1 = r3;
    r2 = 0x000001F8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 464) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 476)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 476));
    *(volatile uint32_t *)((_frame + 568)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 480)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 480)) + 4) = r3;
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 492)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 617)) = (uint8_t)r3;
    r3 = 0x0505u;
    *(volatile uint16_t *)((_frame + 618)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 620)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 109));
    *(volatile uint8_t *)((_frame + 622)) = (uint8_t)r3;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 634)) = (uint8_t)r3;
    r3 = (r4 & ~0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8fca;
L081d8fc6:
    *(volatile uint32_t *)((_frame + 696)) = (uint32_t)r3;
    goto L081d8fce;
L081d8fca:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8fc6;
L081d8fce:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d8fee;
L081d8fd2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8fd4:
    *(volatile uint8_t *)((_frame + 700)) = (uint8_t)r3;
L081d8fd8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000030u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 626)) = (uint8_t)r3;
    if (!fZ) goto L081d901a;
L081d8fe2:
    if (r4 == 0) goto L081d9008;
L081d8fe4:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8ff8;
L081d8fe8:
    *(volatile uint8_t *)((_frame + 626)) = (uint8_t)r4;
    goto L081d9008;
L081d8fee:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d8fd8;
L081d8ff4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8fd4;
L081d8ff8:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8fe8;
L081d8ffc:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8fe8;
L081d9000:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8fe8;
L081d9004:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8fe8;
L081d9008:
    r3 = *(volatile uint8_t *)((_frame + 626));
    *(volatile uint32_t *)((_frame + 464)) = (uint32_t)r3;
    r1 = 0x0600D7F6u;
    r0 = 0x08339318u;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d901a:
    { int64_t _d = (int64_t)(r5) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00001000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 496)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r7;
    if (!fZ) goto L081d90e0;
L081d9024:
    { int64_t _d = (int64_t)(r8) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000008u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000001u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000000u;
    }
L081d902e:
    *(volatile uint32_t *)((_frame + 672)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)((_frame + 492));
    *(volatile uint32_t *)((_frame + 740)) = (uint32_t)r6;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r7;
    r0 = ext_0822ad20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d90ee;
L081d904c:
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r7;
L081d904e:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 937)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 496));
    r3 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r3;
    r7 = sh_lsl(r2, 0x00000013u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d9066;
L081d905e:
    r2 = *(volatile uint32_t *)((_frame + 568));
    r4 = sh_lsl(r2, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d90fa;
L081d9064:
    *(volatile uint32_t *)((_frame + 640)) = (uint32_t)r3;
L081d9066:
    r2 = *(volatile uint32_t *)((_frame + 740));
    r2 = (r2 & 0x00001000u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d912a;
L081d906e:
    { int64_t _d = (int64_t)(r8) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000008u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = 0x00000001u;
    }
    if ((fC && !fZ)) {
        r2 = 0x00000000u;
    }
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 812));
    r4 = sh_lsl(r2, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d9112;
L081d9080:
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
L081d9082:
    r6 = (r6 | r5);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 & 0x00001000u);
    r5 = (r5 & 0x00002000u);
    r3 = (r6 | r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r10;
    if (fZ) goto L081d90b0;
L081d9096:
    r0 = *(volatile uint32_t *)((_frame + 568));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d912e;
L081d909c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r0 = ext_081d8aa8(r0, r1, r2, r3);
    r1 = 0x0600D840u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d90aa:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081d90b0:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000001F8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 464) + 0x00000010u;
    r0 = ext_081d96b0(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 464) + 0x00000010u;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082263f0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r0 = 0x0806u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d9428(r0, r1, r2, r3);
    r3 = 0x1420A14Cu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8f76;
L081d90e0:
    _res = (r5 & 0x0000000Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000106u;
    }
    if (fZ) {
        r3 = 0x0000000Eu;
    }
    goto L081d902e;
L081d90ee:
    r0 = *(volatile uint8_t *)((_frame + 492));
    r0 = ext_0822ad20(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r0;
    goto L081d904e;
L081d90fa:
    r0 = sh_lsl(r2, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d9102;
L081d90fe:
    *(volatile uint32_t *)((_frame + 644)) = (uint32_t)r3;
    goto L081d9066;
L081d9102:
    r1 = sh_lsl(r2, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d910a;
L081d9106:
    *(volatile uint32_t *)((_frame + 648)) = (uint32_t)r3;
    goto L081d9066;
L081d910a:
    r7 = sh_lsl(r2, 0x0000001Cu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint32_t *)((_frame + 652)) = (uint32_t)r3;
    }
    goto L081d9066;
L081d9112:
    r0 = sh_lsl(r2, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d911a;
L081d9116:
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    goto L081d9082;
L081d911a:
    r1 = sh_lsl(r2, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d9122;
L081d911e:
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    goto L081d9082;
L081d9122:
    r2 = sh_lsl(r2, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d9082;
L081d9126:
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    goto L081d9082;
L081d912a:
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r2;
    goto L081d9082;
L081d912e:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9144;
L081d9132:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081d8aa8(r0, r1, r2, r3);
    r1 = 0x0600D86Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d90aa;
L081d9144:
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d915a;
L081d9148:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d8aa8(r0, r1, r2, r3);
    r1 = 0x0600D898u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d90aa;
L081d915a:
    { int64_t _d = (int64_t)(r0) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000008u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d90b0;
L081d915e:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d8aa8(r0, r1, r2, r3);
    r1 = 0x0600D8C4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d90aa;
    return r0;
}
