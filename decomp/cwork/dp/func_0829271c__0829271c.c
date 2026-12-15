/*
 * func_0829271c — S865 CM4 image, flash 0x0829271C, 112 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829271c  push {r4, r5, lr}
 *   0x0829271e  mov r4, r0
 *   0x08292720  sub sp, #0x14
 *   0x08292722  cbnz r0, #0x8292732
 *   0x08292724  ldr r1, [pc, #0x64]
 *   0x08292726  mov r2, r0
 *   0x08292728  ldr r0, [pc, #0x64]
 *   0x0829272a  bl #0x81fc33c
 *   0x0829272e  add sp, #0x14
 *   0x08292730  pop {r4, r5, pc}
 *   0x08292732  movs r1, #0
 *   0x08292734  bl #0x82914ac
 *   0x08292738  mov r2, r0
 *   0x0829273a  cbnz r0, #0x8292740
 *   0x0829273c  ldr r1, [pc, #0x54]
 *   0x0829273e  b #0x8292728
 *   0x08292740  mov r1, sp
 *   0x08292742  str r0, [sp]
 *   0x08292744  movs r0, #0x40
 *   0x08292746  bl #0x827cbd8
 *   0x0829274a  bl #0x829179c
 *   0x0829274e  ldrb r3, [r0, #8]
 *   0x08292750  ldr r1, [pc, #0x44]
 *   0x08292752  mov r5, r0
 *   0x08292754  and r3, r3, #1
 *   0x08292758  ldr r0, [pc, #0x34]
 *   0x0829275a  movs r2, #1
 *   0x0829275c  bl #0x81fc33c
 *   0x08292760  ldrb r3, [r5, #8]
 *   0x08292762  lsls r3, r3, #0x1f
 *   0x08292764  bpl #0x829272e
 *   0x08292766  mov r0, r4
 *   0x08292768  movs r1, #1
 *   0x0829276a  bl #0x82914ac
 *   0x0829276e  mov r4, r0
 *   0x08292770  cmp r0, #0
 *   0x08292772  beq #0x829272e
 *   0x08292774  mov r3, r0
 *   0x08292776  ldr r1, [pc, #0x24]
 *   0x08292778  ldr r0, [pc, #0x14]
 *   0x0829277a  movs r2, #1
 *   0x0829277c  bl #0x81fc33c
 *   0x08292780  mov r1, sp
 *   0x08292782  movs r0, #0x40
 *   0x08292784  str r4, [sp]
 *   0x08292786  bl #0x827cbd8
 *   0x0829278a  b #0x829272e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827cbd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829179c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0829271c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829271c;
L0829271c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L08292732;
L08292724:
    r1 = 0x06032A36u;
    r2 = r0;
L08292728:
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0829272e:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08292732:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082914ac(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08292740;
L0829273c:
    r1 = 0x060329E9u;
    goto L08292728;
L08292740:
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827cbd8(r0, r1, r2, r3);
    r0 = ext_0829179c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r1 = 0x06032650u;
    r5 = r0;
    r3 = (r3 & 0x00000001u);
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0829272e;
L08292766:
    r0 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082914ac(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829272e;
L08292774:
    r3 = r0;
    r1 = 0x0603260Bu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r0 = ext_0827cbd8(r0, r1, r2, r3);
    goto L0829272e;
    return r0;
}
