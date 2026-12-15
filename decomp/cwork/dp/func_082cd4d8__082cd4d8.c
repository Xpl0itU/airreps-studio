/*
 * func_082cd4d8 — S865 CM4 image, flash 0x082CD4D8, 788 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082cd4d8  push {r0, r1, r2, r4, r5, lr}
 *   0x082cd4da  movs r3, #1
 *   0x082cd4dc  strb r3, [r0, #5]
 *   0x082cd4de  ldrb r3, [r1, #2]
 *   0x082cd4e0  strb r3, [r0, #0xe]
 *   0x082cd4e2  ldrb r3, [r1, #3]
 *   0x082cd4e4  strb r3, [r0, #0xf]
 *   0x082cd4e6  ldrb r3, [r1, #4]
 *   0x082cd4e8  strb r3, [r0, #0x10]
 *   0x082cd4ea  ldrb r3, [r1, #5]
 *   0x082cd4ec  strb r3, [r0, #0x11]
 *   0x082cd4ee  ldrb r3, [r1, #6]
 *   0x082cd4f0  strb r3, [r0, #0x12]
 *   0x082cd4f2  ldrb r3, [r1, #7]
 *   0x082cd4f4  strb r3, [r0, #0x13]
 *   0x082cd4f6  ldrb r3, [r1, #8]
 *   0x082cd4f8  strb r3, [r0, #0x14]
 *   0x082cd4fa  ldrb r3, [r1, #9]
 *   0x082cd4fc  strb r3, [r0, #0x15]
 *   0x082cd4fe  mov r4, r1
 *   0x082cd500  ldrh r3, [r1, #0xa]
 *   0x082cd502  strh r3, [r0, #0x16]
 *   0x082cd504  movs r2, #0xc
 *   0x082cd506  mov r5, r0
 *   0x082cd508  add r1, r2
 *   0x082cd50a  adds r0, #0x18
 *   0x082cd50c  bl #0x8309de0
 *   0x082cd510  ldrb r3, [r4, #0x18]
 *   0x082cd512  strb.w r3, [r5, #0x24]
 *   0x082cd516  ldrb r3, [r4, #0x19]
 *   0x082cd518  strb.w r3, [r5, #0x50]
 *   0x082cd51c  ldrh r3, [r4, #0x1a]
 *   0x082cd51e  strh.w r3, [r5, #0x54]
 *   0x082cd522  ldrh r3, [r4, #0x1c]
 *   0x082cd524  strh.w r3, [r5, #0x56]
 *   0x082cd528  ldrh r3, [r4, #0x1e]
 *   0x082cd52a  strh.w r3, [r5, #0x58]
 *   0x082cd52e  ldrh r3, [r4, #0x20]
 *   0x082cd530  strh.w r3, [r5, #0x5a]
 *   0x082cd534  ldrh r3, [r4, #0x22]
 *   0x082cd536  strh.w r3, [r5, #0x5c]
 *   0x082cd53a  ldrh r3, [r4, #0x24]
 *   0x082cd53c  strh.w r3, [r5, #0x5e]
 *   0x082cd540  ldrb.w r3, [r4, #0x26]
 *   0x082cd544  strb.w r3, [r5, #0x60]
 *   0x082cd548  ldrb.w r3, [r4, #0x27]
 *   0x082cd54c  strb.w r3, [r5, #0x61]
 *   0x082cd550  ldrb.w r3, [r4, #0x28]
 *   0x082cd554  strb.w r3, [r5, #0x62]
 *   0x082cd558  ldrb.w r3, [r4, #0x29]
 *   0x082cd55c  strb.w r3, [r5, #0x63]
 *   0x082cd560  ldrb.w r3, [r4, #0x2a]
 *   0x082cd564  strb.w r3, [r5, #0x64]
 *   0x082cd568  ldrh.w r3, [r4, #0x2b]
 *   0x082cd56c  strh.w r3, [r5, #0x66]
 *   0x082cd570  ldrh.w r3, [r4, #0x2d]
 *   0x082cd574  strh.w r3, [r5, #0x68]
 *   0x082cd578  ldrh.w r3, [r4, #0x2f]
 *   0x082cd57c  strh.w r3, [r5, #0x6a]
 *   0x082cd580  ldrh.w r3, [r4, #0x31]
 *   0x082cd584  strh.w r3, [r5, #0x6c]
 *   0x082cd588  ldrh.w r3, [r4, #0x33]
 *   0x082cd58c  strh.w r3, [r5, #0x6e]
 *   0x082cd590  ldr.w r3, [r4, #0x35]
 *   0x082cd594  str r3, [r5, #0x70]
 *   0x082cd596  ldrb.w r3, [r4, #0x39]
 *   0x082cd59a  strb.w r3, [r5, #0x74]
 *   0x082cd59e  ldr.w r3, [r4, #0x3a]
 *   0x082cd5a2  str r3, [r5, #0x78]
 *   0x082cd5a4  ldrh r3, [r4, #0x3e]
 *   0x082cd5a6  strh.w r3, [r5, #0x7c]
 *   0x082cd5aa  ldrh.w r3, [r4, #0x40]
 *   0x082cd5ae  strh.w r3, [r5, #0x7e]
 *   0x082cd5b2  ldrb.w r3, [r4, #0x42]
 *   0x082cd5b6  strb.w r3, [r5, #0x80]
 *   0x082cd5ba  ldr.w r3, [r4, #0x43]
 *   0x082cd5be  str.w r3, [r5, #0x8c]
 *   0x082cd5c2  ldrb.w r3, [r4, #0x47]
 *   0x082cd5c6  strb.w r3, [r5, #0x90]
 *   0x082cd5ca  add.w r1, r4, #0x48
 *   0x082cd5ce  movs r2, #0xa
 *   0x082cd5d0  add.w r0, r5, #0x91
 *   0x082cd5d4  bl #0x8309de0
 *   0x082cd5d8  add.w r1, r4, #0x52
 *   0x082cd5dc  movs r2, #0xa
 *   0x082cd5de  add.w r0, r5, #0x9b
 *   0x082cd5e2  bl #0x8309de0
 *   0x082cd5e6  add.w r1, r4, #0x5c
 *   0x082cd5ea  movs r2, #0x28
 *   0x082cd5ec  add.w r0, r5, #0x340
 *   0x082cd5f0  bl #0x8309de0
 *   0x082cd5f4  ldr.w r3, [r4, #0x177]
 *   0x082cd5f8  movs r2, #6
 *   0x082cd5fa  lsrs r3, r3, #1
 *   0x082cd5fc  strh.w r3, [r5, #0xaa]
 *   0x082cd600  addw r1, r4, #0x1c3
 *   0x082cd604  adds r0, r5, r2
 *   0x082cd606  bl #0x8309de0
 *   0x082cd60a  ldrb.w r3, [r4, #0x84]
 *   0x082cd60e  strb r3, [r5, #0xc]
 *   0x082cd610  ldrb.w r3, [r4, #0x85]
 *   0x082cd614  strb r3, [r5, #0xd]
 *   0x082cd616  ldrb.w r3, [r4, #0x86]
 *   0x082cd61a  strb.w r3, [r5, #0x28]
 *   0x082cd61e  ldrb.w r3, [r4, #0x87]
 *   0x082cd622  strb.w r3, [r5, #0x29]
 *   0x082cd626  ldrh.w r3, [r4, #0x88]
 *   0x082cd62a  strh r3, [r5, #0x2a]
 *   0x082cd62c  ldrh.w r3, [r4, #0x8a]
 *   0x082cd630  strh r3, [r5, #0x2c]
 *   0x082cd632  add.w r1, r4, #0x8c
 *   0x082cd636  movs r2, #3
 *   0x082cd638  add.w r0, r5, #0x30
 *   0x082cd63c  bl #0x8309de0
 *   0x082cd640  ldrb.w r3, [r4, #0x8f]
 *   0x082cd644  strb.w r3, [r5, #0x33]
 *   0x082cd648  ldrb.w r3, [r4, #0x90]
 *   0x082cd64c  strb.w r3, [r5, #0x34]
 *   0x082cd650  add.w r1, r4, #0x91
 *   0x082cd654  movs r2, #0x18
 *   0x082cd656  add.w r0, r5, #0x35
 *   0x082cd65a  bl #0x8309de0
 *   0x082cd65e  ldrh.w r3, [r4, #0xa9]
 *   0x082cd662  strh.w r3, [r5, #0xa8]
 *   0x082cd666  ldrh.w r3, [r4, #0xab]
 *   0x082cd66a  strh.w r3, [r5, #0xac]
 *   0x082cd66e  ldrh.w r3, [r4, #0xad]
 *   0x082cd672  strh.w r3, [r5, #0xb8]
 *   0x082cd676  ldrb.w r3, [r4, #0xaf]
 *   0x082cd67a  strb.w r3, [r5, #0xcc]
 *   0x082cd67e  ldrb.w r3, [r4, #0xb0]
 *   0x082cd682  strb.w r3, [r5, #0xcd]
 *   0x082cd686  ldrb.w r3, [r4, #0xb1]
 *   0x082cd68a  strb.w r3, [r5, #0xce]
 *   0x082cd68e  ldrb.w r3, [r4, #0xb2]
 *   0x082cd692  strb.w r3, [r5, #0xcf]
 *   0x082cd696  ldrb.w r3, [r4, #0xb3]
 *   0x082cd69a  strb.w r3, [r5, #0xd0]
 *   0x082cd69e  ldrb.w r3, [r4, #0xb4]
 *   0x082cd6a2  strb.w r3, [r5, #0xd1]
 *   0x082cd6a6  ldrb.w r3, [r4, #0xb5]
 *   0x082cd6aa  strb.w r3, [r5, #0xd2]
 *   0x082cd6ae  ldrb.w r3, [r4, #0xb6]
 *   0x082cd6b2  strb.w r3, [r5, #0xd3]
 *   0x082cd6b6  add.w r1, r4, #0xb7
 *   0x082cd6ba  movs r2, #0x10
 *   0x082cd6bc  add.w r0, r5, #0xd4
 *   0x082cd6c0  bl #0x8309de0
 *   0x082cd6c4  ldr.w r3, [r4, #0xc7]
 *   0x082cd6c8  str.w r3, [r5, #0x17c]
 *   0x082cd6cc  add.w r1, r4, #0xcb
 *   0x082cd6d0  movs r2, #4
 *   0x082cd6d2  add.w r0, r5, #0x180
 *   0x082cd6d6  bl #0x8309de0
 *   0x082cd6da  add.w r1, r4, #0xcf
 *   0x082cd6de  movs r2, #0xc
 *   0x082cd6e0  add.w r0, r5, #0x184
 *   0x082cd6e4  bl #0x8309de0
 *   0x082cd6e8  add.w r1, r4, #0xdb
 *   0x082cd6ec  movs r2, #0x10
 *   0x082cd6ee  add.w r0, r5, #0x19c
 *   0x082cd6f2  bl #0x8309de0
 *   0x082cd6f6  add.w r1, r4, #0xeb
 *   0x082cd6fa  movs r2, #0x10
 *   0x082cd6fc  add.w r0, r5, #0x1bc
 *   0x082cd700  bl #0x8309de0
 *   0x082cd704  ldrb.w r3, [r4, #0xfb]
 *   0x082cd708  strb.w r3, [r5, #0x1cc]
 *   0x082cd70c  ldrb.w r3, [r4, #0xfc]
 *   0x082cd710  strb.w r3, [r5, #0x1cd]
 *   0x082cd714  ldrb.w r3, [r4, #0xfd]
 *   0x082cd718  strb.w r3, [r5, #0x1ce]
 *   0x082cd71c  ldrb.w r3, [r4, #0xfe]
 *   0x082cd720  strb.w r3, [r5, #0x1cf]
 *   0x082cd724  ldrb.w r3, [r4, #0xff]
 *   0x082cd728  strb.w r3, [r5, #0x1d0]
 *   0x082cd72c  ldrb.w r3, [r4, #0x100]
 *   0x082cd730  strb.w r3, [r5, #0x1d1]
 *   0x082cd734  ldrb.w r3, [r4, #0x101]
 *   0x082cd738  strb.w r3, [r5, #0x1d2]
 *   0x082cd73c  ldrb.w r3, [r4, #0x102]
 *   0x082cd740  strb.w r3, [r5, #0x1d3]
 *   0x082cd744  ldrb.w r3, [r4, #0x103]
 *   0x082cd748  strb.w r3, [r5, #0x1d4]
 *   0x082cd74c  ldrb.w r3, [r4, #0x104]
 *   0x082cd750  strb.w r3, [r5, #0x1d5]
 *   0x082cd754  ldrb.w r3, [r4, #0x105]
 *   0x082cd758  strb.w r3, [r5, #0x1d6]
 *   0x082cd75c  ldrb.w r3, [r4, #0x106]
 *   0x082cd760  strb.w r3, [r5, #0x1d7]
 *   0x082cd764  addw r1, r4, #0x14d
 *   0x082cd768  movs r2, #0x10
 *   0x082cd76a  add.w r0, r5, #0x1d8
 *   0x082cd76e  bl #0x8309de0
 *   0x082cd772  ldrb.w r3, [r4, #0x107]
 *   0x082cd776  strb.w r3, [r5, #0x1e8]
 *   0x082cd77a  ldrb.w r3, [r4, #0x108]
 *   0x082cd77e  strb.w r3, [r5, #0x1e9]
 *   0x082cd782  ldrb.w r3, [r4, #0x109]
 *   0x082cd786  strb.w r3, [r5, #0x260]
 *   0x082cd78a  ldrb.w r3, [r4, #0x10a]
 *   0x082cd78e  strb.w r3, [r5, #0x250]
 *   0x082cd792  addw r1, r4, #0x10b
 *   0x082cd796  movs r2, #8
 *   0x082cd798  add.w r0, r5, #0x254
 *   0x082cd79c  bl #0x8309de0
 *   0x082cd7a0  ldrh.w r3, [r4, #0x10f]
 *   0x082cd7a4  str r3, [sp]
 *   0x082cd7a6  ldr r1, [pc, #0x44]
 *   0x082cd7a8  movs r2, #2
 *   0x082cd7aa  movs r0, #0
 *   0x082cd7ac  bl #0x81fd344
 *   0x082cd7b0  add.w r0, r5, #0x284
 *   0x082cd7b4  ldr r5, [pc, #0x38]
 *   0x082cd7b6  addw r1, r4, #0x113
 *   0x082cd7ba  movs r2, #0xc
 *   0x082cd7bc  bl #0x8309de0
 *   0x082cd7c0  addw r1, r4, #0x11f
 *   0x082cd7c4  movs r2, #8
 *   0x082cd7c6  mov r0, r5
 *   0x082cd7c8  bl #0x8309de0
 *   0x082cd7cc  movs r2, #8
 *   0x082cd7ce  addw r1, r4, #0x127
 *   0x082cd7d2  adds r0, r5, r2
 *   0x082cd7d4  bl #0x8309de0
 *   0x082cd7d8  movs r2, #8
 *   0x082cd7da  addw r1, r4, #0x12f
 *   0x082cd7de  add.w r0, r5, #0x10
 *   0x082cd7e2  add sp, #0xc
 *   0x082cd7e4  pop.w {r4, r5, lr}
 *   0x082cd7e8  b.w #0x8309de0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082cd4d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cd4d8;
L082cd4d8:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 18)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 21)) = (uint8_t)r3;
    r4 = r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22)) = (uint16_t)r3;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = r1 + r2;
    { uint64_t _s = (uint64_t)(r0) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 80)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 84)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 86)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 88)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 90)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 92)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 94)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 96)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 97)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 98)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 99)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 102)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 45));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 47));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 106)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 49));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 108)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 51));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 110)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 53));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 112)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 116)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 58));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 120)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 124)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 126)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 128)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 67));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 140)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 144)) = (uint8_t)r3;
    r1 = r4 + 0x00000048u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000091u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x00000052u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000009Bu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x0000005Cu;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000340u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 375));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 170)) = (uint16_t)r3;
    r1 = r4 + 0x000001C3u;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 133));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 134));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 135));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 42)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint16_t)r3;
    r1 = r4 + 0x0000008Cu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000030u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 143));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint8_t)r3;
    r1 = r4 + 0x00000091u;
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000035u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 169));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 168)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 171));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 172)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 173));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 184)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 175));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 204)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 205)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 177));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 178));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 207)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 179));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 208)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 180));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 209)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 181));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 210)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 182));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 211)) = (uint8_t)r3;
    r1 = r4 + 0x000000B7u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x000000D4u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 199));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 380)) = (uint32_t)r3;
    r1 = r4 + 0x000000CBu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000180u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x000000CFu;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000184u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x000000DBu;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000019Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x000000EBu;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x000001BCu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 251));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 460)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 252));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 461)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 253));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 462)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 254));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 463)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 255));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 464)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 465)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 257));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 258));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 467)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 259));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 468)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 469)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 261));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 470)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 262));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 471)) = (uint8_t)r3;
    r1 = r4 + 0x0000014Du;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x000001D8u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 263));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 488)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 264));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 489)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 265));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 608)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 266));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 592)) = (uint8_t)r3;
    r1 = r4 + 0x0000010Bu;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000254u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 271));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = 0x060C9F54u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r5 + 0x00000284u;
    r5 = 0x142423D0u;
    r1 = r4 + 0x00000113u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x0000011Fu;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000127u;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000012Fu;
    r0 = r5 + 0x00000010u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309de0(r0, r1, r2, r3);
    return r0;
}
