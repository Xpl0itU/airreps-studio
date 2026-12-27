/*
 * fn_0825cb80 — S865 CM4 image, flash 0x0825CB80, 520 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0825cb80  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x0825cb82  mov r5, r1
 *   0x0825cb84  mov r4, r0
 *   0x0825cb86  cbz r0, #0x825cb8a
 *   0x0825cb88  cbnz r1, #0x825cb98
 *   0x0825cb8a  ldr r1, [pc, #0x1fc]
 *   0x0825cb8c  mov r3, r5
 *   0x0825cb8e  movs r2, #1
 *   0x0825cb90  ldr r0, [pc, #0x1f8]
 *   0x0825cb92  bl #0x8309260
 *   0x0825cb96  b #0x825cbc2
 *   0x0825cb98  ldrb r6, [r0]
 *   0x0825cb9a  ldr r1, [pc, #0x1f4]
 *   0x0825cb9c  ldr r0, [pc, #0x1ec]
 *   0x0825cb9e  mov r3, r6
 *   0x0825cba0  movs r2, #1
 *   0x0825cba2  bl #0x8309260
 *   0x0825cba6  cmp r6, #0xc
 *   0x0825cba8  bhi #0x825cbc2
 *   0x0825cbaa  tbb [pc, r6]
 *   0x0825cbbc  adds r0, r4, #1
 *   0x0825cbbe  bl #0x825c93c
 *   0x0825cbc2  add sp, #0x10
 *   0x0825cbc4  pop {r4, r5, r6, pc}
 *   0x0825cbc6  ldrb r0, [r4, #1]
 *   0x0825cbc8  bl #0x825e958
 *   0x0825cbcc  b #0x825cbc2
 *   0x0825cbce  adds r0, r4, #1
 *   0x0825cbd0  bl #0x825e348
 *   0x0825cbd4  b #0x825cbc2
 *   0x0825cbd6  adds r0, r4, #1
 *   0x0825cbd8  bl #0x825e5d4
 *   0x0825cbdc  b #0x825cbc2
 *   0x0825cbde  adds r0, r4, #1
 *   0x0825cbe0  bl #0x825e868
 *   0x0825cbe4  b #0x825cbc2
 *   0x0825cbe6  adds r0, r4, #1
 *   0x0825cbe8  bl #0x825e8fc
 *   0x0825cbec  b #0x825cbc2
 *   0x0825cbee  bl #0x8221b84
 *   0x0825cbf2  cmp r0, #0x20
 *   0x0825cbf4  bne #0x825cbc2
 *   0x0825cbf6  adds r4, #1
 *   0x0825cbf8  ldr r1, [pc, #0x198]
 *   0x0825cbfa  ldr r0, [pc, #0x190]
 *   0x0825cbfc  movs r2, #0
 *   0x0825cbfe  subs r5, #1
 *   0x0825cc00  bl #0x8309260
 *   0x0825cc04  cbz r4, #0x825cc08
 *   0x0825cc06  cbnz r5, #0x825cc14
 *   0x0825cc08  ldr r1, [pc, #0x18c]
 *   0x0825cc0a  movs r2, #0
 *   0x0825cc0c  ldr r0, [pc, #0x17c]
 *   0x0825cc0e  bl #0x8309260
 *   0x0825cc12  b #0x825cbc2
 *   0x0825cc14  cmp r5, #0xe
 *   0x0825cc16  beq #0x825cc20
 *   0x0825cc18  ldr r1, [pc, #0x180]
 *   0x0825cc1a  mov r3, r5
 *   0x0825cc1c  movs r2, #1
 *   0x0825cc1e  b #0x825cb90
 *   0x0825cc20  ldr r6, [pc, #0x17c]
 *   0x0825cc22  mov r2, r5
 *   0x0825cc24  ldr r0, [r6]
 *   0x0825cc26  mov r1, r4
 *   0x0825cc28  bl #0x83056a8
 *   0x0825cc2c  mov r2, r0
 *   0x0825cc2e  cbnz r0, #0x825cc34
 *   0x0825cc30  ldr r1, [pc, #0x170]
 *   0x0825cc32  b #0x825cc0c
 *   0x0825cc34  mov r2, r5
 *   0x0825cc36  mov r1, r4
 *   0x0825cc38  ldr r0, [r6]
 *   0x0825cc3a  bl #0x8309de0
 *   0x0825cc3e  bl #0x825c368
 *   0x0825cc42  b #0x825cbc2
 *   0x0825cc44  bl #0x8221b84
 *   0x0825cc48  cmp r0, #0x20
 *   0x0825cc4a  bne #0x825cbc2
 *   0x0825cc4c  adds r1, r4, #1
 *   0x0825cc4e  add.w r3, r5, #-1
 *   0x0825cc52  beq #0x825cc58
 *   0x0825cc54  cmp r3, #2
 *   0x0825cc56  bhi #0x825cc5e
 *   0x0825cc58  ldr r1, [pc, #0x14c]
 *   0x0825cc5a  movs r2, #1
 *   0x0825cc5c  b #0x825cb90
 *   0x0825cc5e  subs r5, #3
 *   0x0825cc60  movs r2, #2
 *   0x0825cc62  add.w r0, sp, #0xe
 *   0x0825cc66  bl #0x8309de0
 *   0x0825cc6a  ldrh.w r3, [sp, #0xe]
 *   0x0825cc6e  ldr r1, [pc, #0x13c]
 *   0x0825cc70  ldr r0, [pc, #0x118]
 *   0x0825cc72  str r5, [sp]
 *   0x0825cc74  movs r2, #2
 *   0x0825cc76  bl #0x8309260
 *   0x0825cc7a  ldrh.w r0, [sp, #0xe]
 *   0x0825cc7e  mov r2, r5
 *   0x0825cc80  adds r1, r4, #3
 *   0x0825cc82  bl #0x81e640c
 *   0x0825cc86  b #0x825cbc2
 *   0x0825cc88  bl #0x8221b84
 *   0x0825cc8c  cmp r0, #0x20
 *   0x0825cc8e  bne #0x825cbc2
 *   0x0825cc90  adds r5, r4, #1
 *   0x0825cc92  beq #0x825cbc2
 *   0x0825cc94  movs r2, #0
 *   0x0825cc96  ldr r1, [pc, #0x118]
 *   0x0825cc98  ldr r0, [pc, #0xf0]
 *   0x0825cc9a  bl #0x8309260
 *   0x0825cc9e  ldr r3, [pc, #0x100]
 *   0x0825cca0  ldr r2, [r3]
 *   0x0825cca2  cmp r2, #0
 *   0x0825cca4  beq #0x825cbc2
 *   0x0825cca6  ldrb r3, [r2, #0x10]
 *   0x0825cca8  ldrb r0, [r4, #1]
 *   0x0825ccaa  lsls r4, r3, #0x1f
 *   0x0825ccac  and r1, r0, #1
 *   0x0825ccb0  bpl #0x825ccce
 *   0x0825ccb2  ubfx r4, r3, #1, #1
 *   0x0825ccb6  cmp r4, r0
 *   0x0825ccb8  beq #0x825ccce
 *   0x0825ccba  bfi r3, r1, #1, #1
 *   0x0825ccbe  strb r3, [r2, #0x10]
 *   0x0825ccc0  movs r0, #1
 *   0x0825ccc2  bl #0x825e4e8
 *   0x0825ccc6  adds r0, r5, #1
 *   0x0825ccc8  bl #0x825caf8
 *   0x0825cccc  b #0x825cbc2
 *   0x0825ccce  ldrb r3, [r2, #0x10]
 *   0x0825ccd0  bfi r3, r1, #1, #1
 *   0x0825ccd4  strb r3, [r2, #0x10]
 *   0x0825ccd6  b #0x825ccc6
 *   0x0825ccd8  bl #0x8221b84
 *   0x0825ccdc  cmp r0, #0x40
 *   0x0825ccde  bne.w #0x825cbc2
 *   0x0825cce2  ldr r3, [pc, #0xbc]
 *   0x0825cce4  ldr r3, [r3]
 *   0x0825cce6  ldrb.w r2, [r3, #0x26]
 *   0x0825ccea  cmp r2, #0
 *   0x0825ccec  bne.w #0x825cbc2
 *   0x0825ccf0  ldrb r2, [r3, #0x10]
 *   0x0825ccf2  ands r2, r2, #1
 *   0x0825ccf6  bne.w #0x825cbc2
 *   0x0825ccfa  movs r0, #1
 *   0x0825ccfc  strb.w r0, [r3, #0x26]
 *   0x0825cd00  mov r1, r2
 *   0x0825cd02  movs r3, #0xc8
 *   0x0825cd04  bl #0x825c530
 *   0x0825cd08  movs r0, #0x3d
 *   0x0825cd0a  bl #0x825c820
 *   0x0825cd0e  b #0x825cbc2
 *   0x0825cd10  bl #0x8221b84
 *   0x0825cd14  cmp r0, #0x20
 *   0x0825cd16  bne.w #0x825cbc2
 *   0x0825cd1a  ldrb r0, [r4, #1]
 *   0x0825cd1c  bl #0x8243fc4
 *   0x0825cd20  ldrb r0, [r4, #2]
 *   0x0825cd22  bl #0x8243fd0
 *   0x0825cd26  b #0x825cbc2
 *   0x0825cd28  bl #0x8221b84
 *   0x0825cd2c  cmp r0, #0x20
 *   0x0825cd2e  bne.w #0x825cbc2
 *   0x0825cd32  ldrb r0, [r4, #1]
 *   0x0825cd34  bl #0x825f240
 *   0x0825cd38  b #0x825cbc2
 *   0x0825cd3a  ldrb r4, [r4, #1]
 *   0x0825cd3c  bl #0x8221b84
 *   0x0825cd40  cmp r0, #0x20
 *   0x0825cd42  bne #0x825cd50
 *   0x0825cd44  cmp r4, #0
 *   0x0825cd46  bne.w #0x825cbc2
 *   0x0825cd4a  bl #0x8261360
 *   0x0825cd4e  b #0x825cbc2
 *   0x0825cd50  bl #0x8221b84
 *   0x0825cd54  cmp r0, #0x40
 *   0x0825cd56  bne.w #0x825cbc2
 *   0x0825cd5a  cmp r4, #1
 *   0x0825cd5c  bne #0x825cd72
 *   0x0825cd5e  movs r0, #4
 *   0x0825cd60  bl #0x825d1e4
 *   0x0825cd64  movs r3, #0
 *   0x0825cd66  mov r2, r3
 *   0x0825cd68  mov r1, r3
 *   0x0825cd6a  movs r0, #4
 *   0x0825cd6c  bl #0x825d1bc
 *   0x0825cd70  b #0x825cbc2
 *   0x0825cd72  cmp r4, #2
 *   0x0825cd74  bne.w #0x825cbc2
 *   0x0825cd78  movs r0, #5
 *   0x0825cd7a  bl #0x825d1e4
 *   0x0825cd7e  movs r3, #0
 *   0x0825cd80  mov r2, r3
 *   0x0825cd82  mov r1, r3
 *   0x0825cd84  movs r0, #5
 *   0x0825cd86  b #0x825cd6c
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243fd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c820(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c93c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825caf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d1bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d1e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e4e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e8fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261360(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_0825cb80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825cb80;
L0825cb80:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 == 0) goto L0825cb8a;
L0825cb88:
    if (r1 != 0) goto L0825cb98;
L0825cb8a:
    r1 = 0x060B8642u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cb90:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cb98:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060B8687u;
    r0 = 0x08339008u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Cu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825cbc2;
L0825cbaa:
    switch (r6) {
    case 0: goto L0825cbbc;
    case 1: goto L0825cbce;
    case 2: goto L0825cbd6;
    case 3: goto L0825cbde;
    case 4: goto L0825cbe6;
    case 5: goto L0825cbc6;
    case 6: goto L0825cbee;
    case 7: goto L0825cc44;
    case 8: goto L0825cc88;
    case 9: goto L0825ccd8;
    case 10: goto L0825cd10;
    case 11: goto L0825cd28;
    case 12: goto L0825cd3a;
    default: return r0; }
L0825cbbc:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825c93c(r0, r1, r2, r3);
L0825cbc2:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825cbc6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_0825e958(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbce:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e348(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbd6:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e5d4(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbde:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e868(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbe6:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e8fc(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbee:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cbf6:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = 0x060B86BFu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L0825cc08;
L0825cc06:
    if (r5 != 0) goto L0825cc14;
L0825cc08:
    r1 = 0x060B8707u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cc0c:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cc14:
    { int64_t _d = (int64_t)(r5) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825cc20;
L0825cc18:
    r1 = 0x060B875Du;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cb90;
L0825cc20:
    r6 = 0x1423B2E8u;
    r2 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r4;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825cc34;
L0825cc30:
    r1 = 0x060B87BDu;
    goto L0825cc0c;
L0825cc34:
    r2 = r5;
    r1 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = ext_0825c368(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cc44:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cc4c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r5 + 0xFFFFFFFFu;
    if (fZ) goto L0825cc58;
L0825cc54:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825cc5e;
L0825cc58:
    r1 = 0x060B8817u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cb90;
L0825cc5e:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Eu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 1006));
    r1 = 0x060B886Du;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)((_frame + 1006));
    r2 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_081e640c(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cc88:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cc90:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    if (fZ) goto L0825cbc2;
L0825cc94:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060B88C6u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1423B2E8u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825cbc2;
L0825cca6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r4 = sh_lsl(r3, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r0 & 0x00000001u);
    if (!fN) goto L0825ccce;
L0825ccb2:
    r4 = (r3 >> 1) & 0x00000001u;
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825ccce;
L0825ccba:
    r3 = (r3 & ~0x00000002u) | ((r1 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825e4e8(r0, r1, r2, r3);
L0825ccc6:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825caf8(r0, r1, r2, r3);
    goto L0825cbc2;
L0825ccce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r3 = (r3 & ~0x00000002u) | ((r1 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r3;
    goto L0825ccc6;
L0825ccd8:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cce2:
    r3 = 0x1423B2E8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 38));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825ccf0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = (r2 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825ccfa:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 38)) = (uint8_t)r0;
    r1 = r2;
    r3 = 0x000000C8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c530(r0, r1, r2, r3);
    r0 = 0x0000003Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c820(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd10:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd1a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_08243fc4(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = ext_08243fd0(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd28:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd32:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_0825f240(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd3a:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cd50;
L0825cd44:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd4a:
    r0 = ext_08261360(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd50:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd5a:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cd72;
L0825cd5e:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825d1e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r3;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cd6c:
    r0 = ext_0825d1bc(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd72:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd78:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825d1e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r3;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cd6c;
    return r0;
}
