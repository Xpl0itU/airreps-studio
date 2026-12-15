/*
 * func_08206fc4 — S865 CM4 image, flash 0x08206FC4, 558 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08206fc4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08206fc8  ldrb.w ip, [r1, #0x18]
 *   0x08206fcc  sub sp, #0x5c
 *   0x08206fce  mov r4, r1
 *   0x08206fd0  ldrb r1, [r1, #0x1a]
 *   0x08206fd2  str r0, [sp, #0x30]
 *   0x08206fd4  mov r6, ip
 *   0x08206fd6  movs r3, #0
 *   0x08206fd8  lsls r6, r6, #5
 *   0x08206fda  lsls r7, r1, #5
 *   0x08206fdc  mov sb, r3
 *   0x08206fde  movs r0, #0x18
 *   0x08206fe0  uxtb r2, r3
 *   0x08206fe2  cmp r1, r2
 *   0x08206fe4  bhi #0x8207048
 *   0x08206fe6  movs r3, #0
 *   0x08206fe8  mov r2, r3
 *   0x08206fea  mov r8, r3
 *   0x08206fec  mov.w lr, #0x20
 *   0x08206ff0  mov.w sl, #0x18
 *   0x08206ff4  uxtb r1, r3
 *   0x08206ff6  cmp ip, r1
 *   0x08206ff8  bhi #0x8207058
 *   0x08206ffa  adds r0, r6, r7
 *   0x08206ffc  adds r0, #0x24
 *   0x08206ffe  add r0, sb
 *   0x08207000  add r0, r2
 *   0x08207002  add r0, r8
 *   0x08207004  movs r3, #0x24
 *   0x08207006  strd r8, r2, [sp, #0x50]
 *   0x0820700a  strd r3, r7, [sp, #0x40]
 *   0x0820700e  strd sb, r6, [sp, #0x48]
 *   0x08207012  str r0, [sp, #0x3c]
 *   0x08207014  bl #0x820c232
 *   0x08207018  movs r2, #4
 *   0x0820701a  mov r5, r0
 *   0x0820701c  movs r1, #0
 *   0x0820701e  bl #0x820c1fc
 *   0x08207022  cbnz r5, #0x8207084
 *   0x08207024  add r5, sp, #0x40
 *   0x08207026  ldm r5!, {r0, r1, r2, r3}
 *   0x08207028  mov r4, sp
 *   0x0820702a  stm r4!, {r0, r1, r2, r3}
 *   0x0820702c  ldm.w r5, {r0, r1}
 *   0x08207030  stm.w r4, {r0, r1}
 *   0x08207034  movs r2, #1
 *   0x08207036  ldr r0, [pc, #0x1bc]
 *   0x08207038  ldr r3, [sp, #0x3c]
 *   0x0820703a  ldr r1, [pc, #0x1bc]
 *   0x0820703c  bl #0x8309260
 *   0x08207040  ldr r0, [pc, #0x1b8]
 *   0x08207042  add sp, #0x5c
 *   0x08207044  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08207048  ldr r2, [r4, #0x20]
 *   0x0820704a  add.w r2, r2, r3, lsl #5
 *   0x0820704e  adds r3, #1
 *   0x08207050  ldrb r2, [r2, #0x1a]
 *   0x08207052  smlabb sb, r0, r2, sb
 *   0x08207056  b #0x8206fe0
 *   0x08207058  ldr r1, [r4, #0x1c]
 *   0x0820705a  add.w fp, r1, r3, lsl #5
 *   0x0820705e  movs r0, #0
 *   0x08207060  ldrb.w r5, [fp, #0x19]
 *   0x08207064  smlabb r8, lr, r5, r8
 *   0x08207068  uxtb r1, r0
 *   0x0820706a  cmp r5, r1
 *   0x0820706c  bhi #0x8207072
 *   0x0820706e  adds r3, #1
 *   0x08207070  b #0x8206ff4
 *   0x08207072  ldr.w r1, [fp, #0x1c]
 *   0x08207076  add.w r1, r1, r0, lsl #5
 *   0x0820707a  adds r0, #1
 *   0x0820707c  ldrb r1, [r1, #0x1a]
 *   0x0820707e  smlabb r2, sl, r1, r2
 *   0x08207082  b #0x8207068
 *   0x08207084  add.w r3, r5, #0x24
 *   0x08207088  add r7, r3
 *   0x0820708a  str r3, [sp, #0x1c]
 *   0x0820708c  add.w r3, r7, sb
 *   0x08207090  add r6, r3
 *   0x08207092  str r3, [sp, #0x20]
 *   0x08207094  add.w r3, r6, r8
 *   0x08207098  str r3, [sp, #0x28]
 *   0x0820709a  mov.w sl, #0
 *   0x0820709e  ldrb r2, [r4, #0x1a]
 *   0x082070a0  uxtb.w r1, sl
 *   0x082070a4  cmp r2, r1
 *   0x082070a6  bhi #0x82070e4
 *   0x082070a8  movs r3, #0
 *   0x082070aa  str r3, [sp, #0x24]
 *   0x082070ac  ldrb r2, [r4, #0x18]
 *   0x082070ae  ldrb.w r3, [sp, #0x24]
 *   0x082070b2  cmp r2, r3
 *   0x082070b4  bhi #0x8207142
 *   0x082070b6  mov r1, r4
 *   0x082070b8  movs r2, #0x24
 *   0x082070ba  mov r0, r5
 *   0x082070bc  bl #0x820c1e6
 *   0x082070c0  ldr r3, [sp, #0x1c]
 *   0x082070c2  str r3, [r5, #0x20]
 *   0x082070c4  ldr r3, [sp, #0x20]
 *   0x082070c6  str r3, [r5, #0x1c]
 *   0x082070c8  ldr r3, [sp, #0x30]
 *   0x082070ca  ldr r0, [pc, #0x128]
 *   0x082070cc  ldr r1, [pc, #0x130]
 *   0x082070ce  movs r4, #0
 *   0x082070d0  strb r4, [r5, #0x19]
 *   0x082070d2  strb r4, [r5, #0x1b]
 *   0x082070d4  str r4, [r5, #0x14]
 *   0x082070d6  movs r2, #1
 *   0x082070d8  str r5, [r3]
 *   0x082070da  mov r3, r5
 *   0x082070dc  bl #0x8309260
 *   0x082070e0  mov r0, r4
 *   0x082070e2  b #0x8207042
 *   0x082070e4  ldr r3, [sp, #0x1c]
 *   0x082070e6  ldr r0, [r4, #0x20]
 *   0x082070e8  add.w sb, r3, r1, lsl #5
 *   0x082070ec  lsl.w fp, r1, #5
 *   0x082070f0  movs r2, #0x20
 *   0x082070f2  add.w r1, r0, r1, lsl #5
 *   0x082070f6  mov.w r8, #0
 *   0x082070fa  mov r0, sb
 *   0x082070fc  bl #0x820c1e6
 *   0x08207100  strb.w r8, [sb, #0x19]
 *   0x08207104  str.w r7, [sb, #0x1c]
 *   0x08207108  ldrb.w r2, [sb, #0x1a]
 *   0x0820710c  uxtb.w ip, r8
 *   0x08207110  cmp ip, r2
 *   0x08207112  blo #0x8207122
 *   0x08207114  add.w r2, r2, r2, lsl #1
 *   0x08207118  add.w r7, r7, r2, lsl #3
 *   0x0820711c  add.w sl, sl, #1
 *   0x08207120  b #0x820709e
 *   0x08207122  ldr r2, [r4, #0x20]
 *   0x08207124  ldr.w r0, [sb, #0x1c]
 *   0x08207128  add r2, fp
 *   0x0820712a  movs r3, #0x18
 *   0x0820712c  ldr r1, [r2, #0x1c]
 *   0x0820712e  mul ip, r3, ip
 *   0x08207132  mov r2, r3
 *   0x08207134  add r1, ip
 *   0x08207136  add r0, ip
 *   0x08207138  bl #0x820c1e6
 *   0x0820713c  add.w r8, r8, #1
 *   0x08207140  b #0x8207108
 *   0x08207142  ldr r2, [sp, #0x20]
 *   0x08207144  ldr r1, [r4, #0x1c]
 *   0x08207146  add.w r8, r2, r3, lsl #5
 *   0x0820714a  movs r7, #0
 *   0x0820714c  add.w r1, r1, r3, lsl #5
 *   0x08207150  movs r2, #0x20
 *   0x08207152  mov r0, r8
 *   0x08207154  lsl.w sl, r3, #5
 *   0x08207158  bl #0x820c1e6
 *   0x0820715c  strb.w r7, [r8, #0x1a]
 *   0x08207160  str.w r7, [r8, #0x14]
 *   0x08207164  strb.w r7, [r8, #0x18]
 *   0x08207168  str.w r6, [r8, #0x1c]
 *   0x0820716c  ldr r3, [r4, #0x1c]
 *   0x0820716e  add sl, r3
 *   0x08207170  ldr r3, [sp, #0x28]
 *   0x08207172  ldrb.w r2, [sl, #0x19]
 *   0x08207176  uxtb r1, r7
 *   0x08207178  cmp r2, r1
 *   0x0820717a  bhi #0x820718a
 *   0x0820717c  ldrb.w r3, [r8, #0x19]
 *   0x08207180  add.w r6, r6, r3, lsl #5
 *   0x08207184  ldr r3, [sp, #0x24]
 *   0x08207186  adds r3, #1
 *   0x08207188  b #0x82070aa
 *   0x0820718a  ldr.w r0, [sl, #0x1c]
 *   0x0820718e  str r3, [sp, #0x34]
 *   0x08207190  add.w fp, r6, r1, lsl #5
 *   0x08207194  lsls r3, r1, #5
 *   0x08207196  movs r2, #0x20
 *   0x08207198  add.w r1, r0, r1, lsl #5
 *   0x0820719c  mov r0, fp
 *   0x0820719e  str r3, [sp, #0x2c]
 *   0x082071a0  mov.w sb, #0
 *   0x082071a4  bl #0x820c1e6
 *   0x082071a8  ldr r3, [sp, #0x34]
 *   0x082071aa  strb.w sb, [fp, #0x19]
 *   0x082071ae  str.w r3, [fp, #0x1c]
 *   0x082071b2  ldrb.w r2, [fp, #0x1a]
 *   0x082071b6  uxtb.w ip, sb
 *   0x082071ba  cmp r2, ip
 *   0x082071bc  bhi #0x82071ca
 *   0x082071be  add.w r2, r2, r2, lsl #1
 *   0x082071c2  add.w r3, r3, r2, lsl #3
 *   0x082071c6  adds r7, #1
 *   0x082071c8  b #0x8207172
 *   0x082071ca  str r3, [sp, #0x34]
 *   0x082071cc  movs r3, #0x18
 *   0x082071ce  mul ip, r3, ip
 *   0x082071d2  ldr.w r2, [sl, #0x1c]
 *   0x082071d6  ldr r3, [sp, #0x2c]
 *   0x082071d8  ldr.w r0, [fp, #0x1c]
 *   0x082071dc  add r2, r3
 *   0x082071de  add r0, ip
 *   0x082071e0  ldr r1, [r2, #0x1c]
 *   0x082071e2  movs r2, #0x18
 *   0x082071e4  add r1, ip
 *   0x082071e6  bl #0x820c1e6
 *   0x082071ea  add.w sb, sb, #1
 *   0x082071ee  ldr r3, [sp, #0x34]
 *   0x082071f0  b #0x82071b2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c232(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_08206fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08206fc4;
L08206fc4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    r4 = r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 26));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r6 = r12;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = sh_lsl(r6, 0x00000005u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = sh_lsl(r1, 0x00000005u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = r3;
    r0 = 0x00000018u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08206fe0:
    r2 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207048;
L08206fe6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r8 = r3;
    lr_ = 0x00000020u;
    r10 = 0x00000018u;
L08206ff4:
    r1 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207058;
L08206ffa:
    { uint64_t _s = (uint64_t)(r6) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r9;
    r0 = r0 + r2;
    r0 = r0 + r8;
    r3 = 0x00000024u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 968)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = ext_0820c232(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    if (r5 != 0) goto L08207084;
L08207024:
    r5 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000040u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 12);
    r5 += 16;
    r4 = (uint32_t)(uintptr_t)(_frame + 896);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12) = r3;
    r4 += 16;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338CC0u;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r1 = 0x0606863Du;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
L08207042:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08207048:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = r2 + sh_lsl(r3, 5u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 26));
    r9 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu) + (int32_t)r9);
    goto L08206fe0;
L08207058:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r11 = r1 + sh_lsl(r3, 5u);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 25));
    r8 = (uint32_t)((int32_t)(int16_t)(lr_ & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r8);
L08207068:
    r1 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207072;
L0820706e:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08206ff4;
L08207072:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28));
    r1 = r1 + sh_lsl(r0, 5u);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 26));
    r2 = (uint32_t)((int32_t)(int16_t)(r10 & 0xFFFFu) * (int32_t)(int16_t)(r1 & 0xFFFFu) + (int32_t)r2);
    goto L08207068;
L08207084:
    r3 = r5 + 0x00000024u;
    r7 = r7 + r3;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = r7 + r9;
    r6 = r6 + r3;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = r6 + r8;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r10 = 0x00000000u;
L0820709e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r1 = r10 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082070e4;
L082070a8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082070aa:
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint8_t *)((_frame + 932));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207142;
L082070b6:
    r1 = r4;
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    r0 = 0x08338CC0u;
    r1 = 0x06068699u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint8_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    goto L08207042;
L082070e4:
    r3 = *(volatile uint32_t *)((_frame + 924));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r9 = r3 + sh_lsl(r1, 5u);
    r11 = r1 << (0x00000005u & 0xFFu);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + sh_lsl(r1, 5u);
    r8 = 0x00000000u;
    r0 = r9;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 25)) = (uint8_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28)) = (uint32_t)r7;
L08207108:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 26));
    r12 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r12) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r2)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08207122;
L08207114:
    r2 = r2 + sh_lsl(r2, 1u);
    r7 = r7 + sh_lsl(r2, 3u);
    r10 = r10 + 0x00000001u;
    goto L0820709e;
L08207122:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28));
    r2 = r2 + r11;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r12 = r3 * r12;
    r2 = r3;
    r1 = r1 + r12;
    r0 = r0 + r12;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r8 = r8 + 0x00000001u;
    goto L08207108;
L08207142:
    r2 = *(volatile uint32_t *)((_frame + 928));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r8 = r2 + sh_lsl(r3, 5u);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + sh_lsl(r3, 5u);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r10 = r3 << (0x00000005u & 0xFFu);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 26)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r10 = r10 + r3;
    r3 = *(volatile uint32_t *)((_frame + 936));
L08207172:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 25));
    r1 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820718a;
L0820717c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 25));
    r6 = r6 + sh_lsl(r3, 5u);
    r3 = *(volatile uint32_t *)((_frame + 932));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082070aa;
L0820718a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 28));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r11 = r6 + sh_lsl(r1, 5u);
    r3 = sh_lsl(r1, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + sh_lsl(r1, 5u);
    r0 = r11;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r9 = 0x00000000u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 25)) = (uint8_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28)) = (uint32_t)r3;
L082071b2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 26));
    r12 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082071ca;
L082071be:
    r2 = r2 + sh_lsl(r2, 1u);
    r3 = r3 + sh_lsl(r2, 3u);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08207172;
L082071ca:
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r3 * r12;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 28));
    r3 = *(volatile uint32_t *)((_frame + 940));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28));
    r2 = r2 + r3;
    r0 = r0 + r12;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r12;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
    r3 = *(volatile uint32_t *)((_frame + 948));
    goto L082071b2;
    return r0;
}
