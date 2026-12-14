/*
 * func_0827a5f0 — S865 CM4 image, flash 0x0827A5F0, 376 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827a5f0  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0827a5f4  sub sp, #0x14
 *   0x0827a5f6  mov r3, r1
 *   0x0827a5f8  str r2, [sp]
 *   0x0827a5fa  mov r5, r0
 *   0x0827a5fc  mov r6, r1
 *   0x0827a5fe  ldr r0, [pc, #0x168]
 *   0x0827a600  ldr r1, [pc, #0x168]
 *   0x0827a602  mov r4, r2
 *   0x0827a604  movs r7, #0
 *   0x0827a606  movs r2, #2
 *   0x0827a608  str r7, [sp, #0xc]
 *   0x0827a60a  bl #0x81fc2e4
 *   0x0827a60e  ldr r3, [pc, #0x160]
 *   0x0827a610  ldrb r2, [r3]
 *   0x0827a612  ldr r3, [pc, #0x160]
 *   0x0827a614  mov r8, r3
 *   0x0827a616  cmp r2, r7
 *   0x0827a618  bls #0x827a638
 *   0x0827a61a  ldrh r1, [r3, #2]
 *   0x0827a61c  cmp r1, r6
 *   0x0827a61e  add.w r3, r3, #0x1c
 *   0x0827a622  bne #0x827a6e6
 *   0x0827a624  mov.w sb, #0x1c
 *   0x0827a628  mul sb, sb, r7
 *   0x0827a62c  add.w r0, r8, sb
 *   0x0827a630  bl #0x827a140
 *   0x0827a634  cmp r0, #0
 *   0x0827a636  bne #0x827a698
 *   0x0827a638  movs r7, #0
 *   0x0827a63a  ldr r1, [pc, #0x13c]
 *   0x0827a63c  mov r3, r7
 *   0x0827a63e  cmp r3, #0x14
 *   0x0827a640  bne #0x827a6ea
 *   0x0827a642  cmp r7, #0
 *   0x0827a644  beq #0x827a6fc
 *   0x0827a646  mov r0, r7
 *   0x0827a648  bl #0x827a140
 *   0x0827a64c  cmp r0, #0
 *   0x0827a64e  beq #0x827a6fc
 *   0x0827a650  movs r2, #0x24
 *   0x0827a652  movs r1, #0
 *   0x0827a654  mov r0, r4
 *   0x0827a656  bl #0x828380c
 *   0x0827a65a  ldrh r3, [r5, #0x1c]
 *   0x0827a65c  rsbs r2, r3, #0
 *   0x0827a65e  uxth r2, r2
 *   0x0827a660  cmp r2, #1
 *   0x0827a662  itte hi
 *   0x0827a664  adds r3, #1
 *   0x0827a666  uxth r3, r3
 *   0x0827a668  movs r3, #0x40
 *   0x0827a66a  strh r3, [r5, #0x1c]
 *   0x0827a66c  ldrh r3, [r4, #0x14]
 *   0x0827a66e  str r5, [r4, #0xc]
 *   0x0827a670  movs r2, #0
 *   0x0827a672  orr r3, r3, #1
 *   0x0827a676  strh r6, [r4, #0x1c]
 *   0x0827a678  strb r2, [r4, #0x1e]
 *   0x0827a67a  strh r3, [r4, #0x14]
 *   0x0827a67c  ldrh r3, [r5, #0x1c]
 *   0x0827a67e  strh r3, [r4, #0x16]
 *   0x0827a680  strh r2, [r4, #0x18]
 *   0x0827a682  ldr r3, [r7, #4]
 *   0x0827a684  str r3, [r4, #0x10]
 *   0x0827a686  ldrb r3, [r7]
 *   0x0827a688  cbz r3, #0x827a6de
 *   0x0827a68a  movs r2, #0x38
 *   0x0827a68c  movs r1, #0
 *   0x0827a68e  add.w r0, r4, #0x24
 *   0x0827a692  bl #0x82665c0
 *   0x0827a696  b #0x827a6de
 *   0x0827a698  movs r2, #0x24
 *   0x0827a69a  movs r1, #0
 *   0x0827a69c  mov r0, r4
 *   0x0827a69e  ldrb.w sb, [r8, sb]
 *   0x0827a6a2  bl #0x828380c
 *   0x0827a6a6  ldrh r3, [r5, #0x1c]
 *   0x0827a6a8  rsbs r2, r3, #0
 *   0x0827a6aa  uxth r2, r2
 *   0x0827a6ac  cmp r2, #1
 *   0x0827a6ae  itte hi
 *   0x0827a6b0  adds r3, #1
 *   0x0827a6b2  uxth r3, r3
 *   0x0827a6b4  movs r3, #0x40
 *   0x0827a6b6  strh r3, [r5, #0x1c]
 *   0x0827a6b8  ldrh r3, [r4, #0x14]
 *   0x0827a6ba  str r5, [r4, #0xc]
 *   0x0827a6bc  movs r2, #0
 *   0x0827a6be  orr r3, r3, #1
 *   0x0827a6c2  strh r6, [r4, #0x1c]
 *   0x0827a6c4  strb r2, [r4, #0x1e]
 *   0x0827a6c6  strh r3, [r4, #0x14]
 *   0x0827a6c8  ldrh r3, [r5, #0x1c]
 *   0x0827a6ca  strh r3, [r4, #0x16]
 *   0x0827a6cc  movs r3, #0x1c
 *   0x0827a6ce  mla r7, r3, r7, r8
 *   0x0827a6d2  strh r2, [r4, #0x18]
 *   0x0827a6d4  ldr r3, [r7, #4]
 *   0x0827a6d6  str r3, [r4, #0x10]
 *   0x0827a6d8  cmp.w sb, #0
 *   0x0827a6dc  bne #0x827a68a
 *   0x0827a6de  movs r0, #0
 *   0x0827a6e0  add sp, #0x14
 *   0x0827a6e2  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0827a6e6  adds r7, #1
 *   0x0827a6e8  b #0x827a616
 *   0x0827a6ea  ldr r2, [r1], #4
 *   0x0827a6ee  mov r7, r2
 *   0x0827a6f0  cbz r2, #0x827a6f8
 *   0x0827a6f2  ldrh r2, [r2, #2]
 *   0x0827a6f4  cmp r2, r6
 *   0x0827a6f6  beq #0x827a642
 *   0x0827a6f8  adds r3, #1
 *   0x0827a6fa  b #0x827a63e
 *   0x0827a6fc  add r0, sp, #0xc
 *   0x0827a6fe  bl #0x81fd9d0
 *   0x0827a702  ldr r2, [sp, #0xc]
 *   0x0827a704  movs r3, #0
 *   0x0827a706  cmp r3, r0
 *   0x0827a708  blo #0x827a71a
 *   0x0827a70a  ldr r0, [pc, #0x5c]
 *   0x0827a70c  ldr r1, [pc, #0x6c]
 *   0x0827a70e  mov r3, r6
 *   0x0827a710  movs r2, #1
 *   0x0827a712  bl #0x81fc33c
 *   0x0827a716  ldr r0, [pc, #0x68]
 *   0x0827a718  b #0x827a6e0
 *   0x0827a71a  ldr.w r1, [r2, r3, lsl #2]
 *   0x0827a71e  ldrh r1, [r1, #2]
 *   0x0827a720  cmp r1, r6
 *   0x0827a722  lsl.w r7, r3, #2
 *   0x0827a726  bne #0x827a764
 *   0x0827a728  movs r2, #0x24
 *   0x0827a72a  movs r1, #0
 *   0x0827a72c  mov r0, r4
 *   0x0827a72e  bl #0x828380c
 *   0x0827a732  ldrh r3, [r5, #0x1c]
 *   0x0827a734  rsbs r2, r3, #0
 *   0x0827a736  uxth r2, r2
 *   0x0827a738  cmp r2, #1
 *   0x0827a73a  itte hi
 *   0x0827a73c  adds r3, #1
 *   0x0827a73e  uxth r3, r3
 *   0x0827a740  movs r3, #0x40
 *   0x0827a742  strh r3, [r5, #0x1c]
 *   0x0827a744  ldrh r3, [r4, #0x14]
 *   0x0827a746  str r5, [r4, #0xc]
 *   0x0827a748  movs r0, #0
 *   0x0827a74a  orr r3, r3, #1
 *   0x0827a74e  strh r6, [r4, #0x1c]
 *   0x0827a750  strb r0, [r4, #0x1e]
 *   0x0827a752  strh r3, [r4, #0x14]
 *   0x0827a754  ldrh r3, [r5, #0x1c]
 *   0x0827a756  strh r3, [r4, #0x16]
 *   0x0827a758  ldr r3, [sp, #0xc]
 *   0x0827a75a  strh r0, [r4, #0x18]
 *   0x0827a75c  ldr r3, [r3, r7]
 *   0x0827a75e  ldr r3, [r3, #4]
 *   0x0827a760  str r3, [r4, #0x10]
 *   0x0827a762  b #0x827a6e0
 *   0x0827a764  adds r3, #1
 *   0x0827a766  b #0x827a706
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd9d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a140(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_0827a5f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0827a5f0;
L0827a5f0:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r1;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r5 = r0;
    r6 = r1;
    r0 = 0x0830F7B7u;
    r1 = 0x0604046Fu;
    r4 = r2;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r7;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0832CABCu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x0832CA30u;
    r8 = r3;
L0827a616:
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827a638;
L0827a61a:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r1) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r6)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + 0x0000001Cu;
    if (!fZ) goto L0827a6e6;
L0827a624:
    r9 = 0x0000001Cu;
    r9 = r9 * r7;
    r0 = r8 + r9;
    r0 = ext_0827a140(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a698;
L0827a638:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x142414B8u;
    r3 = r7;
L0827a63e:
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a6ea;
L0827a642:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a6fc;
L0827a646:
    r0 = r7;
    r0 = ext_0827a140(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a6fc;
L0827a650:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r3 = _res;
    }
    if ((_itfC && !_itfZ)) {
        r3 = r3 & 0xFFFFu;
    }
    if ((!_itfC || _itfZ)) {
        r3 = 0x00000040u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint16_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    if (r3 == 0) goto L0827a6de;
L0827a68a:
    r2 = 0x00000038u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000024u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    goto L0827a6de;
L0827a698:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r3 = _res;
    }
    if ((_itfC && !_itfZ)) {
        r3 = r3 & 0xFFFFu;
    }
    if ((!_itfC || _itfZ)) {
        r3 = 0x00000040u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint16_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r3 * r7 + r8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a68a;
L0827a6de:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827a6e0:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a6e6:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0827a616;
L0827a6ea:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 4;
    r7 = r2;
    if (r2 == 0) goto L0827a6f8;
L0827a6f2:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a642;
L0827a6f8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827a63e;
L0827a6fc:
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r0 = ext_081fd9d0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 988));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827a706:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0827a71a;
L0827a70a:
    r0 = 0x0830F7B7u;
    r1 = 0x060403E1u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = 0x14000003u;
    goto L0827a6e0;
L0827a71a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2)));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    { int64_t _d = (int64_t)(r1) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r6)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r3 << (0x00000002u & 0xFFu);
    if (!fZ) goto L0827a764;
L0827a728:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r3 = _res;
    }
    if ((_itfC && !_itfZ)) {
        r3 = r3 & 0xFFFFu;
    }
    if ((!_itfC || _itfZ)) {
        r3 = 0x00000040u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint16_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    goto L0827a6e0;
L0827a764:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827a706;
    return r0;
}
