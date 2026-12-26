/*
 * fn_0830c414 — S865 CM4 image, flash 0x0830C414, 108 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0830c414  strb r0, [r0, #0x10]
 *   0x0830c416  str r7, [r5, #0x74]
 *   0x0830c418  ldr r7, [r4, #0x44]
 *   0x0830c41a  lsls r5, r4, #1
 *   0x0830c41c  str r4, [r4, #0x34]
 *   0x0830c41e  ldr r0, [r7, #0x74]
 *   0x0830c420  strb r0, [r4, #0x10]
 *   0x0830c422  str r7, [r5, #0x74]
 *   0x0830c424  ldr r7, [r4, #0x44]
 *   0x0830c426  movs r0, #0x65
 *   0x0830c428  str r0, [r6, #0x54]
 *   0x0830c42a  movs r0, #0x72
 *   0x0830c42c  str r5, [r4, #0x40]
 *   0x0830c42e  strb r5, [r5, #0xd]
 *   0x0830c430  lsrs r5, r1, #8
 *   0x0830c432  str r0, [r0, #0x40]
 *   0x0830c434  ldrb r3, [r4, #1]
 *   0x0830c436  movs r0, #0x6f
 *   0x0830c438  ldr r4, [r6, #0x74]
 *   0x0830c43a  str r7, [r4, #0x74]
 *   0x0830c43c  str r4, [r5, #0x54]
 *   0x0830c43e  strb r7, [r5, #0xc]
 *   0x0830c440  str r4, [r6, #0x54]
 *   0x0830c442  movs r0, #0x70
 *   0x0830c444  strb r3, [r6, #0x11]
 *   0x0830c446  strb r7, [r5, #1]
 *   0x0830c448  lsrs r5, r1, #8
 *   0x0830c44a  strb r0, [r0, #0xc]
 *   0x0830c44c  str r4, [r6, #0x54]
 *   0x0830c44e  lsls r0, r6, #1
 *   0x0830c450  str r4, [r4, #0x34]
 *   0x0830c452  ldr r0, [r7, #0x74]
 *   0x0830c454  strb r0, [r4, #0xc]
 *   0x0830c456  str r4, [r6, #0x14]
 *   0x0830c458  strb r2, [r6, #0x11]
 *   0x0830c45a  strb r0, [r4, #0xc]
 *   0x0830c45c  str r4, [r6, #0x54]
 *   0x0830c45e  movs r0, #0x70
 *   0x0830c460  ldr r4, [r6, #0x74]
 *   0x0830c462  strb r0, [r4, #0x10]
 *   0x0830c464  strb r1, [r4, #9]
 *   0x0830c466  str r7, [r4, #0x54]
 *   0x0830c468  movs r0, #0x74
 *   0x0830c46a  str r3, [r4, #0x14]
 *   0x0830c46c  ldr r0, [r6, #0x14]
 *   0x0830c46e  movs r0, #0x64
 *   0x0830c470  str r5, [r4, #0x40]
 *   0x0830c472  lsrs r5, r1, #8
 *   0x0830c474  str r0, [r0, #0x60]
 *   0x0830c476  ldr r0, [r6, #0x54]
 *   0x0830c478  ldr r4, [r5, #0x74]
 *   0x0830c47a  ldr r3, [r4, #0x34]
 *   0x0830c47c  ldr r4, [pc, #0]
 *   0x0830c47e  str r7, [r5, #0x34]
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_0830c414(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0830c414;
L0830c414:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r5 = sh_lsl(r4, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 116));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r0 = 0x00000065u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint32_t)r0;
    r0 = 0x00000072u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r5;
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = 0x0000006Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 116)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 84)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint32_t)r4;
    r0 = 0x00000070u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r7;
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint32_t)r4;
    r0 = sh_lsl(r6, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 116));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint32_t)r4;
    r0 = 0x00000070u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r7;
    r0 = 0x00000074u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r5;
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 96)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r4 = 0x6372536Bu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint32_t)r7;
    return r0;
}
