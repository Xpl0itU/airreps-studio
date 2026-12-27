/*
 * fn_0835f984 — S865 CM4 image, flash 0x0835F984, 10586 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0835f984  push {r4, r5, r6, r7, lr}
 *   0x0835f986  ldrh r4, [r0]
 *   0x0835f988  ldr r1, [pc, #0x148]
 *   0x0835f98a  add r4, r0
 *   0x0835f98c  sub sp, #0x14
 *   0x0835f98e  ldrb r3, [r4, #4]
 *   0x0835f990  ldrb r6, [r4, #-0x2]
 *   0x0835f994  str r3, [sp, #8]
 *   0x0835f996  ldrb r3, [r4, #3]
 *   0x0835f998  str r3, [sp, #4]
 *   0x0835f99a  ldrb r3, [r4, #2]
 *   0x0835f99c  str r3, [sp]
 *   0x0835f99e  ldrb r3, [r4, #1]
 *   0x0835f9a0  mov r5, r0
 *   0x0835f9a2  movs r2, #4
 *   0x0835f9a4  movs r0, #1
 *   0x0835f9a6  bl #0x8366168
 *   0x0835f9aa  ldrb r3, [r4, #1]
 *   0x0835f9ac  cmp r3, #0xff
 *   0x0835f9ae  bne #0x835f9b6
 *   0x0835f9b0  ldrb r2, [r4, #2]
 *   0x0835f9b2  cmp r2, #0xff
 *   0x0835f9b4  beq #0x835fab4
 *   0x0835f9b6  and r3, r3, #3
 *   0x0835f9ba  movs r0, #0
 *   0x0835f9bc  ldr r2, [pc, #0x118]
 *   0x0835f9be  mov.w r1, #0x1b4
 *   0x0835f9c2  mla r1, r1, r6, r2
 *   0x0835f9c6  ldr.w r1, [r1, #0x57c]
 *   0x0835f9ca  ldrb r7, [r1, #8]
 *   0x0835f9cc  bfi r7, r3, #2, #2
 *   0x0835f9d0  strb r7, [r1, #8]
 *   0x0835f9d2  cmp r0, #0
 *   0x0835f9d4  bne #0x835faba
 *   0x0835f9d6  ldrb r1, [r4, #2]
 *   0x0835f9d8  and r1, r1, #3
 *   0x0835f9dc  mov.w r3, #0x1b4
 *   0x0835f9e0  mla r3, r3, r6, r2
 *   0x0835f9e4  ldr.w r7, [r3, #0x57c]
 *   0x0835f9e8  ldrb.w ip, [r7, #0xa]
 *   0x0835f9ec  bfi ip, r1, #6, #2
 *   0x0835f9f0  strb.w ip, [r7, #0xa]
 *   0x0835f9f4  ldr.w r1, [r3, #0x57c]
 *   0x0835f9f8  ldrb.w ip, [r4, #3]
 *   0x0835f9fc  ldrb r7, [r1, #9]
 *   0x0835f9fe  bfi r7, ip, #4, #4
 *   0x0835fa02  strb r7, [r1, #9]
 *   0x0835fa04  ldr.w r3, [r3, #0x57c]
 *   0x0835fa08  ldrb r7, [r4, #4]
 *   0x0835fa0a  ldrb r1, [r3, #0xb]
 *   0x0835fa0c  bfi r1, r7, #4, #4
 *   0x0835fa10  strb r1, [r3, #0xb]
 *   0x0835fa12  ldrb.w r3, [r2, #0x154]
 *   0x0835fa16  lsls r7, r3, #0x1b
 *   0x0835fa18  bpl #0x835fa1e
 *   0x0835fa1a  lsls r1, r3, #0x18
 *   0x0835fa1c  bmi #0x835fa22
 *   0x0835fa1e  lsls r3, r3, #0x1c
 *   0x0835fa20  bpl #0x835fa72
 *   0x0835fa22  mov.w r3, #0x1b4
 *   0x0835fa26  mla r3, r3, r6, r2
 *   0x0835fa2a  ldr.w r1, [r3, #0x57c]
 *   0x0835fa2e  ldr r3, [pc, #0xac]
 *   0x0835fa30  ldrb r7, [r1, #8]
 *   0x0835fa32  ldrb.w ip, [r3, #0x3c4]
 *   0x0835fa36  ubfx r7, r7, #2, #2
 *   0x0835fa3a  bfi ip, r7, #2, #2
 *   0x0835fa3e  strb.w ip, [r3, #0x3c4]
 *   0x0835fa42  ldrb r7, [r1, #0xa]
 *   0x0835fa44  ldrb.w ip, [r3, #0x3c6]
 *   0x0835fa48  lsrs r7, r7, #6
 *   0x0835fa4a  bfi ip, r7, #6, #2
 *   0x0835fa4e  strb.w ip, [r3, #0x3c6]
 *   0x0835fa52  ldrb r7, [r1, #9]
 *   0x0835fa54  ldrb.w ip, [r3, #0x3c5]
 *   0x0835fa58  lsrs r7, r7, #4
 *   0x0835fa5a  bfi ip, r7, #4, #4
 *   0x0835fa5e  strb.w ip, [r3, #0x3c5]
 *   0x0835fa62  ldrb r1, [r1, #0xb]
 *   0x0835fa64  ldrb.w r7, [r3, #0x3c7]
 *   0x0835fa68  lsrs r1, r1, #4
 *   0x0835fa6a  bfi r7, r1, #4, #4
 *   0x0835fa6e  strb.w r7, [r3, #0x3c7]
 *   0x0835fa72  ldrb r3, [r4, #3]
 *   0x0835fa74  cbnz r3, #0x835fabe
 *   0x0835fa76  ldrb r3, [r4, #4]
 *   0x0835fa78  subs r1, r3, #0
 *   0x0835fa7a  it ne
 *   0x0835fa7c  movs r1, #1
 *   0x0835fa7e  mov.w r3, #0x1b4
 *   0x0835fa82  mla r2, r3, r6, r2
 *   0x0835fa86  strb.w r1, [r2, #0x714]
 *   0x0835fa8a  cbz r0, #0x835fac2
 *   0x0835fa8c  ldrb r2, [r4, #3]
 *   0x0835fa8e  ldrb r3, [r4, #4]
 *   0x0835fa90  mov r0, r6
 *   0x0835fa92  bl #0x83622de
 *   0x0835fa96  mov r2, r0
 *   0x0835fa98  cbnz r0, #0x835fad0
 *   0x0835fa9a  ldr r1, [pc, #0x44]
 *   0x0835fa9c  movs r0, #1
 *   0x0835fa9e  bl #0x8366168
 *   0x0835faa2  ldr r1, [pc, #0x40]
 *   0x0835faa4  ldr r0, [pc, #0x40]
 *   0x0835faa6  movw r2, #0x147f
 *   0x0835faaa  add sp, #0x14
 *   0x0835faac  pop.w {r4, r5, r6, r7, lr}
 *   0x0835fab0  b.w #0x8366848
 *   0x0835fab4  movs r0, #1
 *   0x0835fab6  movs r3, #0
 *   0x0835fab8  b #0x835f9bc
 *   0x0835faba  movs r1, #0
 *   0x0835fabc  b #0x835f9dc
 *   0x0835fabe  movs r1, #1
 *   0x0835fac0  b #0x835fa7e
 *   0x0835fac2  mov r1, r0
 *   0x0835fac4  mov r0, r5
 *   0x0835fac6  add sp, #0x14
 *   0x0835fac8  pop.w {r4, r5, r6, r7, lr}
 *   0x0835facc  b.w #0x83622d4
 *   0x0835fad0  add sp, #0x14
 *   0x0835fad2  pop {r4, r5, r6, r7, pc}
 *   0x083622d4  ldrh r3, [r0]
 *   0x083622d6  add r3, r0
 *   0x083622d8  strb r1, [r3, #1]
 *   0x083622da  b.w #0x8362458
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083622de(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0835f984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835f984;
L0835f984:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060D0327u;
    r4 = r4 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r5 = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835f9b6;
L0835f9b0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835fab4;
L0835f9b6:
    r3 = (r3 & 0x00000003u);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835f9bc:
    r2 = 0x04025B98u;
    r1 = 0x000001B4u;
    r1 = r1 * r6 + r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1404));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r7 = (r7 & ~0x0000000Cu) | ((r3 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835faba;
L0835f9d6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r1 = (r1 & 0x00000003u);
L0835f9dc:
    r3 = 0x000001B4u;
    r3 = r3 * r6 + r2;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1404));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r12 = (r12 & ~0x000000C0u) | ((r1 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint8_t)r12;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1404));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    r7 = (r7 & ~0x000000F0u) | ((r12 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9)) = (uint8_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1404));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r1 = (r1 & ~0x000000F0u) | ((r7 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 340));
    r7 = sh_lsl(r3, 0x0000001Bu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835fa1e;
L0835fa1a:
    r1 = sh_lsl(r3, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835fa22;
L0835fa1e:
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835fa72;
L0835fa22:
    r3 = 0x000001B4u;
    r3 = r3 * r6 + r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1404));
    r3 = 0x04297350u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964));
    r7 = (r7 >> 2) & 0x00000003u;
    r12 = (r12 & ~0x0000000Cu) | ((r7 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966));
    r7 = sh_lsr(r7, 0x00000006u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = (r12 & ~0x000000C0u) | ((r7 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965));
    r7 = sh_lsr(r7, 0x00000004u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = (r12 & ~0x000000F0u) | ((r7 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965)) = (uint8_t)r12;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 11));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967));
    r1 = sh_lsr(r1, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = (r7 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967)) = (uint8_t)r7;
L0835fa72:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    if (r3 != 0) goto L0835fabe;
L0835fa76:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000001u;
    }
L0835fa7e:
    r3 = 0x000001B4u;
    r2 = r3 * r6 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1812)) = (uint8_t)r1;
    if (r0 == 0) goto L0835fac2;
L0835fa8c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = r6;
    r0 = ext_083622de(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0835fad0;
L0835fa9a:
    r1 = 0x060D0374u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r1 = 0x08331515u;
    r0 = 0x0832E881u;
    r2 = 0x147Fu;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0835fab4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835f9bc;
L0835faba:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835f9dc;
L0835fabe:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835fa7e;
L0835fac2:
    r1 = r0;
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L083622d4;
L0835fad0:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L083622d4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    return r0;
    return r0;
}
