/*
 * func_08272764 — S865 CM4 image, flash 0x08272764, 298 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272764  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x08272768  mov r5, r2
 *   0x0827276a  sub sp, #0x14
 *   0x0827276c  mov r6, r0
 *   0x0827276e  mov r8, r1
 *   0x08272770  ldr r0, [pc, #0x11c]
 *   0x08272772  mov r7, r3
 *   0x08272774  movs r2, #1
 *   0x08272776  mov r3, r1
 *   0x08272778  ldr r1, [pc, #0x118]
 *   0x0827277a  bl #0x81fc2e4
 *   0x0827277e  mov r4, r5
 *   0x08272780  cbz r6, #0x82727bc
 *   0x08272782  cbnz r5, #0x827278e
 *   0x08272784  movs r5, #0
 *   0x08272786  mov r0, r5
 *   0x08272788  add sp, #0x14
 *   0x0827278a  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0827278e  ldr r1, [pc, #0x108]
 *   0x08272790  ldr r0, [pc, #0xfc]
 *   0x08272792  mov r3, r8
 *   0x08272794  movs r2, #1
 *   0x08272796  bl #0x81fc33c
 *   0x0827279a  ldrh r3, [r5, #4]
 *   0x0827279c  strh.w r3, [sp, #0xc]
 *   0x082727a0  add r0, sp, #0xc
 *   0x082727a2  movs r3, #0x13
 *   0x082727a4  strb.w r3, [sp, #0xe]
 *   0x082727a8  bl #0x8271d2c
 *   0x082727ac  ldrh r3, [r5, #4]
 *   0x082727ae  ldr r1, [pc, #0xec]
 *   0x082727b0  str r0, [sp]
 *   0x082727b2  movs r2, #2
 *   0x082727b4  ldr r0, [pc, #0xd8]
 *   0x082727b6  bl #0x81fc33c
 *   0x082727ba  b #0x8272784
 *   0x082727bc  ldrh.w r0, [r7, #5]
 *   0x082727c0  ldrh r3, [r5, #4]
 *   0x082727c2  cmp r3, r0
 *   0x082727c4  beq #0x8272862
 *   0x082727c6  mov r1, r6
 *   0x082727c8  bl #0x8281984
 *   0x082727cc  ldr r3, [pc, #0xd0]
 *   0x082727ce  mov r4, r0
 *   0x082727d0  movw r2, #0x36b0
 *   0x082727d4  ldr r0, [pc, #0xcc]
 *   0x082727d6  mov r1, r5
 *   0x082727d8  bl #0x8282cb4
 *   0x082727dc  ldr r0, [pc, #0xc4]
 *   0x082727de  movs r1, #1
 *   0x082727e0  bl #0x8282d90
 *   0x082727e4  ldrb r3, [r4, #0x1a]
 *   0x082727e6  orr r3, r3, #2
 *   0x082727ea  strb r3, [r4, #0x1a]
 *   0x082727ec  ldr r3, [pc, #0xb4]
 *   0x082727ee  ldrb r5, [r7, #4]
 *   0x082727f0  cmp r8, r3
 *   0x082727f2  beq #0x8272804
 *   0x082727f4  ldr r2, [pc, #0xb0]
 *   0x082727f6  movw r3, #0x64f
 *   0x082727fa  add.w r1, r2, #0x49
 *   0x082727fe  movs r0, #0
 *   0x08272800  bl #0x81fc7fc
 *   0x08272804  cmp r5, #0x3e
 *   0x08272806  beq #0x8272784
 *   0x08272808  ldr r5, [pc, #0xa0]
 *   0x0827280a  ldr.w r1, [r5, #0x130]
 *   0x0827280e  cbz r1, #0x8272822
 *   0x08272810  movw r3, #0x656
 *   0x08272814  ldr r2, [pc, #0x98]
 *   0x08272816  movs r0, #0
 *   0x08272818  bl #0x82824b0
 *   0x0827281c  movs r3, #0
 *   0x0827281e  str.w r3, [r5, #0x130]
 *   0x08272822  movs r2, #8
 *   0x08272824  adds r1, r7, #7
 *   0x08272826  add.w r0, r4, #0x6c
 *   0x0827282a  bl #0x8283798
 *   0x0827282e  ldrb r3, [r4, #0x1a]
 *   0x08272830  lsls r3, r3, #0x1f
 *   0x08272832  bpl #0x827288a
 *   0x08272834  ldr r2, [r4, #0x68]
 *   0x08272836  cbz r2, #0x827288a
 *   0x08272838  movs r1, #0
 *   0x0827283a  ldr r0, [pc, #0x78]
 *   0x0827283c  bl #0x8272104
 *   0x08272840  ldr r2, [pc, #0x6c]
 *   0x08272842  ldr r1, [r4, #0x68]
 *   0x08272844  movw r3, #0x65e
 *   0x08272848  mov r5, r0
 *   0x0827284a  movs r0, #0
 *   0x0827284c  bl #0x82824b0
 *   0x08272850  movs r3, #1
 *   0x08272852  strb.w r3, [r4, #0x77]
 *   0x08272856  mov r0, r4
 *   0x08272858  bl #0x82817f4
 *   0x0827285c  movs r3, #0
 *   0x0827285e  str r3, [r4, #0x68]
 *   0x08272860  b #0x8272786
 *   0x08272862  ldr.w sb, [pc, #0x5c]
 *   0x08272866  ldrh.w r3, [sb]
 *   0x0827286a  cmp r3, #0
 *   0x0827286c  beq #0x82727e4
 *   0x0827286e  ldr r5, [pc, #0x48]
 *   0x08272870  ldr r1, [r5]
 *   0x08272872  cmp r1, #0
 *   0x08272874  beq #0x82727e4
 *   0x08272876  ldr r3, [pc, #0x28]
 *   0x08272878  ldr r0, [pc, #0x28]
 *   0x0827287a  movw r2, #0x36b0
 *   0x0827287e  bl #0x8282cb4
 *   0x08272882  strh.w r6, [sb]
 *   0x08272886  str r6, [r5]
 *   0x08272888  b #0x82727dc
 *   0x0827288a  ldr r5, [pc, #0x30]
 *   0x0827288c  b #0x8272786
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082817f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08272764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272764;
L08272764:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r2;
    r6 = r0;
    r8 = r1;
    r0 = 0x0830F803u;
    r7 = r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x06049ECDu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r4 = r5;
    if (r6 == 0) goto L082727bc;
L08272782:
    if (r5 != 0) goto L0827278e;
L08272784:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08272786:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827278e:
    r1 = 0x06049E7Eu;
    r0 = 0x0830F803u;
    r3 = r8;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r0 = ext_08271d2c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06049E0Cu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L08272784;
L082727bc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272862;
L082727c6:
    r1 = r6;
    r0 = ext_08281984(r0, r1, r2, r3);
    r3 = 0x08272765u;
    r4 = r0;
    r2 = 0x36B0u;
    r0 = 0x0C01043Eu;
    r1 = r5;
    r0 = ext_08282cb4(r0, r1, r2, r3);
L082727dc:
    r0 = 0x0C01043Eu;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282d90(r0, r1, r2, r3);
L082727e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint8_t)r3;
    r3 = 0x0C01043Eu;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272804;
L082727f4:
    r2 = 0x060D674Cu;
    r3 = 0x064Fu;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08272804:
    { int64_t _d = (int64_t)(r5) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000003Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272784;
L08272808:
    r5 = 0x14241518u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    if (r1 == 0) goto L08272822;
L08272810:
    r3 = 0x0656u;
    r2 = 0x0832C3B5u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304)) = (uint32_t)r3;
L08272822:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4 + 0x0000006Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827288a;
L08272834:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    if (r2 == 0) goto L0827288a;
L08272838:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1000000Au;
    r0 = ext_08272104(r0, r1, r2, r3);
    r2 = 0x0832C3B5u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r3 = 0x065Eu;
    r5 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 119)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082817f4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
    goto L08272786;
L08272862:
    r9 = 0x14241434u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082727e4;
L0827286e:
    r5 = 0x14241430u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082727e4;
L08272876:
    r3 = 0x08272765u;
    r0 = 0x0C01043Eu;
    r2 = 0x36B0u;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    goto L082727dc;
L0827288a:
    r5 = 0x03FFFFF1u;
    goto L08272786;
    return r0;
}
