/*
 * fn_081d0074 — S865 CM4 image, flash 0x081D0074, 116 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081d0074  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x081d0078  ldr r6, [pc, #0x6c]
 *   0x081d007a  ldr r7, [pc, #0x70]
 *   0x081d007c  ldr.w r8, [pc, #0x78]
 *   0x081d0080  movs r4, #0
 *   0x081d0082  cmp r4, #0x20
 *   0x081d0084  bne #0x81d008c
 *   0x081d0086  add sp, #0x10
 *   0x081d0088  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x081d008c  ldr r3, [pc, #0x60]
 *   0x081d008e  ldr r5, [r3, #0xc]
 *   0x081d0090  lsls r3, r5, #0x17
 *   0x081d0092  bpl #0x81d00a4
 *   0x081d0094  mov r0, r6
 *   0x081d0096  bl #0x81d003c
 *   0x081d009a  ldr r3, [pc, #0x58]
 *   0x081d009c  movs r1, #0
 *   0x081d009e  ldr r3, [r3, #0x20]
 *   0x081d00a0  mov r0, r6
 *   0x081d00a2  blx r3
 *   0x081d00a4  movs r1, #1
 *   0x081d00a6  lsls r1, r4
 *   0x081d00a8  tst r1, r5
 *   0x081d00aa  beq #0x81d00e4
 *   0x081d00ac  ldr r3, [pc, #0x40]
 *   0x081d00ae  ldr r3, [r3]
 *   0x081d00b0  ands r1, r3
 *   0x081d00b2  str r1, [sp, #4]
 *   0x081d00b4  bne #0x81d00e4
 *   0x081d00b6  orr r5, r4, #0x2000000
 *   0x081d00ba  orr r5, r5, #0x10000
 *   0x081d00be  mov r0, r5
 *   0x081d00c0  bl #0x81d003c
 *   0x081d00c4  ldr r3, [pc, #0x2c]
 *   0x081d00c6  ldr.w r3, [r3, r4, lsl #2]
 *   0x081d00ca  cbz r3, #0x81d00e4
 *   0x081d00cc  cmp r4, #7
 *   0x081d00ce  ldr r1, [sp, #4]
 *   0x081d00d0  bhi #0x81d00e0
 *   0x081d00d2  ldr.w r2, [r7, r4, lsl #3]
 *   0x081d00d6  str r2, [sp, #8]
 *   0x081d00d8  ldr.w r2, [r8, r4, lsl #3]
 *   0x081d00dc  str r2, [sp, #0xc]
 *   0x081d00de  add r1, sp, #8
 *   0x081d00e0  mov r0, r5
 *   0x081d00e2  blx r3
 *   0x081d00e4  adds r4, #1
 *   0x081d00e6  b #0x81d0082
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d003c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d0074(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081d0074;
L081d0074:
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
    r6 = 0x02010008u;
    r7 = 0x0428FC9Cu;
    r8 = 0x0428FCA0u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d0082:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d008c;
L081d0086:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d008c:
    r3 = 0xA2210000u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = sh_lsl(r5, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d00a4;
L081d0094:
    r0 = r6;
    r0 = ext_081d003c(r0, r1, r2, r3);
    r3 = 0x0830C850u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r0 = r6;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L081d00a4:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r1, r4);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r1 & r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d00e4;
L081d00ac:
    r3 = 0xA2210000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = (r1 & r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    if (!fZ) goto L081d00e4;
L081d00b6:
    r5 = (r4 | 0x02000000u);
    r5 = (r5 | 0x00010000u);
    r0 = r5;
    r0 = ext_081d003c(r0, r1, r2, r3);
    r3 = 0x0830C850u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    if (r3 == 0) goto L081d00e4;
L081d00cc:
    { int64_t _d = (int64_t)(r4) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000007u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 988));
    if ((fC && !fZ)) goto L081d00e0;
L081d00d2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r4 << 3)));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + (r4 << 3)));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
L081d00e0:
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L081d00e4:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081d0082;
    return r0;
}
