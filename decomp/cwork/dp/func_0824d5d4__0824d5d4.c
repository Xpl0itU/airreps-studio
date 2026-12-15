/*
 * func_0824d5d4 — S865 CM4 image, flash 0x0824D5D4, 530 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0824d5d4  push {r4, r5, r6, r7, lr}
 *   0x0824d5d6  sub sp, #0x34
 *   0x0824d5d8  mov r6, r0
 *   0x0824d5da  mov r7, r1
 *   0x0824d5dc  mov r4, r2
 *   0x0824d5de  bl #0x81fdb00
 *   0x0824d5e2  cmp r6, #7
 *   0x0824d5e4  mov r5, r0
 *   0x0824d5e6  bne #0x824d6d2
 *   0x0824d5e8  ldr r3, [pc, #0x1fc]
 *   0x0824d5ea  cmp r7, r3
 *   0x0824d5ec  bne.w #0x824d70e
 *   0x0824d5f0  cmp r4, #0
 *   0x0824d5f2  beq.w #0x824d70e
 *   0x0824d5f6  ldr r3, [r4, #8]
 *   0x0824d5f8  lsls r3, r3, #0x17
 *   0x0824d5fa  itet pl
 *   0x0824d5fc  ldr r3, [r4, #0xc]
 *   0x0824d5fe  movs r3, #0
 *   0x0824d600  ubfx r3, r3, #8, #1
 *   0x0824d604  cmp r0, #0x40
 *   0x0824d606  bne.w #0x824d70e
 *   0x0824d60a  cmp r3, #0
 *   0x0824d60c  beq #0x824d70e
 *   0x0824d60e  ldr r1, [pc, #0x1dc]
 *   0x0824d610  ldr r0, [pc, #0x1dc]
 *   0x0824d612  ldr r4, [pc, #0x1e0]
 *   0x0824d614  movs r2, #0
 *   0x0824d616  bl #0x8309260
 *   0x0824d61a  bl #0x824d008
 *   0x0824d61e  movs r3, #0
 *   0x0824d620  strd r3, r3, [sp, #0x28]
 *   0x0824d624  ldrsh.w r3, [r4, #7]
 *   0x0824d628  str r3, [sp, #0xc]
 *   0x0824d62a  ldrb r3, [r4, #2]
 *   0x0824d62c  str r3, [sp, #8]
 *   0x0824d62e  ldr.w r3, [r4, #3]
 *   0x0824d632  str r3, [sp, #4]
 *   0x0824d634  ldrb r3, [r4, #1]
 *   0x0824d636  str r3, [sp]
 *   0x0824d638  ldrb r3, [r4]
 *   0x0824d63a  ldr r1, [pc, #0x1bc]
 *   0x0824d63c  ldr r0, [pc, #0x1b0]
 *   0x0824d63e  movs r2, #5
 *   0x0824d640  bl #0x8309260
 *   0x0824d644  ldrb r2, [r4]
 *   0x0824d646  ldr r3, [pc, #0x1b4]
 *   0x0824d648  cbz r2, #0x824d6ae
 *   0x0824d64a  ldr.w r1, [r4, #3]
 *   0x0824d64e  ldr r2, [r3, #4]
 *   0x0824d650  cmp r1, r2
 *   0x0824d652  bne #0x824d670
 *   0x0824d654  ldrb r1, [r4, #1]
 *   0x0824d656  ldrb r2, [r3, #1]
 *   0x0824d658  cmp r1, r2
 *   0x0824d65a  bne #0x824d670
 *   0x0824d65c  ldrb r1, [r4, #2]
 *   0x0824d65e  ldrb r2, [r3, #2]
 *   0x0824d660  cmp r1, r2
 *   0x0824d662  bne #0x824d670
 *   0x0824d664  ldrsh.w r1, [r4, #7]
 *   0x0824d668  ldrsh.w r2, [r3, #8]
 *   0x0824d66c  cmp r1, r2
 *   0x0824d66e  beq #0x824d6ae
 *   0x0824d670  ldr r1, [pc, #0x18c]
 *   0x0824d672  movs r2, #8
 *   0x0824d674  add r0, sp, #0x28
 *   0x0824d676  bl #0x8309de0
 *   0x0824d67a  bl #0x824d0a4
 *   0x0824d67e  movs r3, #8
 *   0x0824d680  add r2, sp, #0x28
 *   0x0824d682  movs r1, #0x6c
 *   0x0824d684  movs r0, #1
 *   0x0824d686  bl #0x8255668
 *   0x0824d68a  ldrsh.w r3, [sp, #0x2e]
 *   0x0824d68e  str r3, [sp, #8]
 *   0x0824d690  ldr.w r3, [sp, #0x2a]
 *   0x0824d694  str r3, [sp, #4]
 *   0x0824d696  ldrb.w r3, [sp, #0x29]
 *   0x0824d69a  str r3, [sp]
 *   0x0824d69c  ldr r1, [pc, #0x164]
 *   0x0824d69e  ldrb.w r3, [sp, #0x28]
 *   0x0824d6a2  str r0, [sp, #0xc]
 *   0x0824d6a4  movs r2, #5
 *   0x0824d6a6  ldr r0, [pc, #0x148]
 *   0x0824d6a8  bl #0x8309260
 *   0x0824d6ac  b #0x824d70e
 *   0x0824d6ae  ldrb r2, [r3, #1]
 *   0x0824d6b0  cmp r2, #0
 *   0x0824d6b2  ite ne
 *   0x0824d6b4  movs r2, #1
 *   0x0824d6b6  movs r2, #0
 *   0x0824d6b8  strb.w r2, [sp, #0x28]
 *   0x0824d6bc  beq #0x824d67a
 *   0x0824d6be  ldrb r2, [r3, #2]
 *   0x0824d6c0  strb.w r2, [sp, #0x29]
 *   0x0824d6c4  ldr r2, [r3, #4]
 *   0x0824d6c6  ldrh r3, [r3, #8]
 *   0x0824d6c8  str.w r2, [sp, #0x2a]
 *   0x0824d6cc  strh.w r3, [sp, #0x2e]
 *   0x0824d6d0  b #0x824d67a
 *   0x0824d6d2  cmp r6, #1
 *   0x0824d6d4  bne #0x824d738
 *   0x0824d6d6  cmp r7, #0x6a
 *   0x0824d6d8  bne #0x824d712
 *   0x0824d6da  ldrsh.w r3, [r4, #0xe]
 *   0x0824d6de  str r3, [sp, #0xc]
 *   0x0824d6e0  ldr.w r3, [r4, #0xa]
 *   0x0824d6e4  str r3, [sp, #8]
 *   0x0824d6e6  ldrb r3, [r4, #9]
 *   0x0824d6e8  str r3, [sp, #4]
 *   0x0824d6ea  ldrb r3, [r4, #8]
 *   0x0824d6ec  ldr r1, [pc, #0x118]
 *   0x0824d6ee  str r3, [sp]
 *   0x0824d6f0  movs r2, #5
 *   0x0824d6f2  mov r3, r0
 *   0x0824d6f4  ldr r0, [pc, #0xf8]
 *   0x0824d6f6  bl #0x8309260
 *   0x0824d6fa  movs r3, #0
 *   0x0824d6fc  str r3, [sp]
 *   0x0824d6fe  ldrsh.w r3, [r4, #0xe]
 *   0x0824d702  ldr.w r2, [r4, #0xa]
 *   0x0824d706  ldrb r1, [r4, #9]
 *   0x0824d708  ldrb r0, [r4, #8]
 *   0x0824d70a  bl #0x824d0b4
 *   0x0824d70e  add sp, #0x34
 *   0x0824d710  pop {r4, r5, r6, r7, pc}
 *   0x0824d712  cmp r7, #0x6b
 *   0x0824d714  bne #0x824d70e
 *   0x0824d716  ldrsh.w r3, [r4, #0xc]
 *   0x0824d71a  str r3, [sp, #4]
 *   0x0824d71c  ldr r3, [r4, #8]
 *   0x0824d71e  str r3, [sp]
 *   0x0824d720  ldr r1, [pc, #0xe8]
 *   0x0824d722  mov r3, r0
 *   0x0824d724  movs r2, #3
 *   0x0824d726  ldr r0, [pc, #0xc8]
 *   0x0824d728  bl #0x8309260
 *   0x0824d72c  ldr r1, [r4, #8]
 *   0x0824d72e  ldrsh.w r0, [r4, #0xc]
 *   0x0824d732  bl #0x82fd8ae
 *   0x0824d736  b #0x824d70e
 *   0x0824d738  cmp r6, #0x10
 *   0x0824d73a  bne #0x824d70e
 *   0x0824d73c  ldrb r3, [r4]
 *   0x0824d73e  cmp r3, #0x53
 *   0x0824d740  bne #0x824d70e
 *   0x0824d742  movs r3, #0
 *   0x0824d744  strd r3, r3, [sp, #0x1c]
 *   0x0824d748  strd r3, r3, [sp, #0x24]
 *   0x0824d74c  add r3, sp, #0x28
 *   0x0824d74e  str r3, [sp]
 *   0x0824d750  add r2, sp, #0x20
 *   0x0824d752  add r3, sp, #0x24
 *   0x0824d754  add r1, sp, #0x1c
 *   0x0824d756  mov r0, r4
 *   0x0824d758  bl #0x8255704
 *   0x0824d75c  ldr r3, [sp, #0x1c]
 *   0x0824d75e  cmp r3, #1
 *   0x0824d760  bne #0x824d70e
 *   0x0824d762  ldr r3, [sp, #0x20]
 *   0x0824d764  cmp r3, #0x6c
 *   0x0824d766  bne #0x824d70e
 *   0x0824d768  cmp r5, #0x20
 *   0x0824d76a  bne #0x824d70e
 *   0x0824d76c  ldr r3, [sp, #0x24]
 *   0x0824d76e  ldr r2, [pc, #0x8c]
 *   0x0824d770  ldrb r4, [r3]
 *   0x0824d772  ldrb r5, [r3, #1]
 *   0x0824d774  ldr.w r6, [r3, #2]
 *   0x0824d778  ldrsh.w r7, [r3, #6]
 *   0x0824d77c  ldrb r3, [r2, #1]
 *   0x0824d77e  cmp r4, r3
 *   0x0824d780  beq #0x824d7ae
 *   0x0824d782  ldr r1, [pc, #0x8c]
 *   0x0824d784  ldr r0, [pc, #0x68]
 *   0x0824d786  str r4, [sp]
 *   0x0824d788  movs r2, #2
 *   0x0824d78a  bl #0x8309260
 *   0x0824d78e  movs r0, #0
 *   0x0824d790  mov r3, r6
 *   0x0824d792  mov r2, r5
 *   0x0824d794  mov r1, r4
 *   0x0824d796  strd r7, r0, [sp]
 *   0x0824d79a  bl #0x824d120
 *   0x0824d79e  strd r5, r6, [sp]
 *   0x0824d7a2  strd r7, r0, [sp, #8]
 *   0x0824d7a6  ldr r1, [pc, #0x6c]
 *   0x0824d7a8  mov r3, r4
 *   0x0824d7aa  movs r2, #5
 *   0x0824d7ac  b #0x824d6a6
 *   0x0824d7ae  cbz r4, #0x824d7da
 *   0x0824d7b0  ldrb r3, [r2, #2]
 *   0x0824d7b2  ldr r1, [r2, #4]
 *   0x0824d7b4  ldrsh.w r2, [r2, #8]
 *   0x0824d7b8  cmp r5, r3
 *   0x0824d7ba  bne #0x824d7c4
 *   0x0824d7bc  cmp r6, r1
 *   0x0824d7be  bne #0x824d7c4
 *   0x0824d7c0  cmp r2, r7
 *   0x0824d7c2  beq #0x824d7da
 *   0x0824d7c4  strd r2, r7, [sp, #0xc]
 *   0x0824d7c8  strd r1, r6, [sp, #4]
 *   0x0824d7cc  ldr r0, [pc, #0x20]
 *   0x0824d7ce  ldr r1, [pc, #0x48]
 *   0x0824d7d0  str r5, [sp]
 *   0x0824d7d2  movs r2, #6
 *   0x0824d7d4  bl #0x8309260
 *   0x0824d7d8  b #0x824d78e
 *   0x0824d7da  ldr r1, [pc, #0x40]
 *   0x0824d7dc  ldr r0, [pc, #0x10]
 *   0x0824d7de  movs r2, #0
 *   0x0824d7e0  bl #0x830a300
 *   0x0824d7e4  b #0x824d70e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824d008(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824d0a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824d0b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824d120(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255704(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd8ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0824d5d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824d5d4;
L0824d5d4:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r4 = r2;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L0824d6d2;
L0824d5e8:
    r3 = 0xF8210002u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d5f0:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824d70e;
L0824d5f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    }
    if (fN) {
        r3 = 0x00000000u;
    }
    if (!fN) {
        r3 = (r3 >> 8) & 0x00000001u;
    }
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d60a:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824d70e;
L0824d60e:
    r1 = 0x060A7F21u;
    r0 = 0x08339008u;
    r4 = 0x1423AF64u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0824d008(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + 7)));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060A7F7Au;
    r0 = 0x08339008u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x1423AF58u;
    if (r2 == 0) goto L0824d6ae;
L0824d64a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d670;
L0824d654:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d670;
L0824d65c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d670;
L0824d664:
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + 7)));
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 8)));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824d6ae;
L0824d670:
    r1 = 0x1423AF65u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000028u;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0824d67a:
    r0 = ext_0824d0a4(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000028u;
    r1 = 0x0000006Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255668(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 998)));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 994));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 993));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060A8025u;
    r3 = *(volatile uint8_t *)((_frame + 992));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824d6a6:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0824d70e;
L0824d6ae:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    if (fZ) {
        r2 = 0x00000000u;
    }
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r2;
    if (fZ) goto L0824d67a;
L0824d6be:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)((_frame + 993)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)((_frame + 994)) = (uint32_t)r2;
    *(volatile uint16_t *)((_frame + 998)) = (uint16_t)r3;
    goto L0824d67a;
L0824d6d2:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d738;
L0824d6d6:
    { int64_t _d = (int64_t)(r7) - (0x0000006Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000006Au)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d712;
L0824d6da:
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + 14)));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x060A809Fu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + 14)));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = ext_0824d0b4(r0, r1, r2, r3);
L0824d70e:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824d712:
    { int64_t _d = (int64_t)(r7) - (0x0000006Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000006Bu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d716:
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + 12)));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060A8119u;
    r3 = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + 12)));
    r0 = ext_082fd8ae(r0, r1, r2, r3);
    goto L0824d70e;
L0824d738:
    { int64_t _d = (int64_t)(r6) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000010u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d73c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000053u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000053u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d742:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 988)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = r4;
    r0 = ext_08255704(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d762:
    r3 = *(volatile uint32_t *)((_frame + 984));
    { int64_t _d = (int64_t)(r3) - (0x0000006Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000006Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d768:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d70e;
L0824d76c:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = 0x1423AF58u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r7 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 6)));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824d7ae;
L0824d782:
    r1 = 0x060A8179u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0824d78e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r2 = r5;
    r1 = r4;
    *(volatile uint32_t *)((_frame + 952)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    r0 = ext_0824d120(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 952)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 960)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r0;
    r1 = 0x060A828Au;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824d6a6;
L0824d7ae:
    if (r4 == 0) goto L0824d7da;
L0824d7b0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + 8)));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d7c4;
L0824d7bc:
    { int64_t _d = (int64_t)(r6) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r1)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824d7c4;
L0824d7c0:
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824d7da;
L0824d7c4:
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 956)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r6;
    r0 = 0x08339008u;
    r1 = 0x060A81CEu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0824d78e;
L0824d7da:
    r1 = 0x060A824Bu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L0824d70e;
    return r0;
}
