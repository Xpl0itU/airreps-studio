/*
 * app_fn_08344e98 -- S865 stock function at 0x08344e98.
 *
 * C conversion (Task FI2, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI2 run,
 * 2026-12-19): standard seeded differential PASS (128 cases,
 * under the environment call model below); generic directed
 * corpora 74+64 compared, zero failures; bespoke formed
 * corpora 2 compared, zero failures; block coverage 22/22
 * (full).
 * This is one of the six FP-arithmetic records (vcvt):
 * its candidate is built hard-float under the per-record
 * declaration (gen_band.FP_HARD, verify_dn.build_cand
 * mechanism check: no __aeabi_* FP libcalls, candidate
 * disassembly contains VFP arithmetic), the Task FI tier
 * that closed RESULTS-FH section 4.3's ceiling.
 * Completion: the function gates twice on ext_08366a38
 * (arguments 0x17, then 0x1a); any nonzero first answer
 * routes every seeded input into the arm at 0x08344ea8,
 * which executes wfi — the core waits for an interrupt
 * the runner never raises, so no std case completed at
 * all (Task FH: std INCONCLUSIVE, 0 comparable). The
 * record is declared for the DZ environment call model
 * (verify_dz.ENV_MODEL): ext_08366a38 answers 0, the
 * environment's idle case, routing down the non-waiting
 * arm; the model is a fixed answer sequence applied
 * identically to both sides. The last 4 blocks fell to
 * two bespoke cases carrying the same model: one pokes
 * the state cell (literal at 0x0834519c) to 0 for the
 * 0x08344f38 arm; the other models the two downstream
 * callees to 0 and pokes the accumulator cells to 0 for
 * the 0x08344f62 / 0x08344f6c / 0x0834517a arms.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_08343148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083431a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345a24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345a88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366008(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366198(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083663e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366408(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366508(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366618(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083666a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083668d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366a38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366b28(uint32_t, uint32_t, uint32_t, uint32_t);
void pb_sleep_enter(void); /* PB-B2 PA-15 (decomp/src/rust/teardown_log.rs) */
void pb_wake(uint32_t cause); /* PB-B2 PA-15 */

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t app_fn_08344e98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s0 = 0;
    uint32_t s13 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08344e98;
L08344e98:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    /* cpsid (no observable effect in model) */
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366a38(r0, r1, r2, r3);
    if (r0 == 0) goto L08344ee8;
L08344ea8:
    pb_sleep_enter(); /* PB-B2 PA-15: SLEEP-transition log + registry notify, at the head of the wfi arm */
    r5 = 0x1422F638u;
    r0 = 0xDEADCAFEu;
    r0 = ext_083668d8(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    /* dsb (no observable effect in model) */
    /* wfi (no observable effect in model) */
    /* isb (no observable effect in model) */
    pb_wake(1u); /* PB-B2 PA-15: wake-cause record + wake log/notify; cause PB_WAKE_CAUSE_INTERRUPT — the only cause the wfi arm evidences (NOTES-B2) */
    r6 = 0x1422F628u;
    r4 = 0x1422F65Cu;
    r1 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = r4;
    r0 = ext_083431a0(r0, r1, r2, r3);
    r1 = 0x1422F648u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
L08344ee2:
    /* cpsie (no observable effect in model) */
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08344ee8:
    r0 = 0x0000001Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366a38(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08344ea8;
L08344ef4:
    r6 = 0x1422F668u;
    r1 = 0x1422F640u;
    r4 = 0x1422F66Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L08344f38;
L08344f04:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r7;
    r0 = ext_08366618(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x1422F660u;
    r0 = r0 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L08344f1a:
    r0 = ext_083666a8(r0, r1, r2, r3);
    r8 = 0x14206DA0u;
    if (r0 != 0) goto L08344f44;
L08344f24:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    s0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = r2;
    r0 = 0x000003E8u;
    r0 = ext_08366198(r0, r1, r2, r3);
    goto L08344ee2;
L08344f38:
    r0 = ext_08366618(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r0 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    goto L08344f1a;
L08344f44:
    { int64_t _d = (int64_t)(r5) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000014u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x1422F63Cu;
    r11 = 0x1422F62Cu;
    r9 = 0x1422F664u;
    r7 = 0x1422F674u;
    if ((!fC || fZ)) goto L083450b4;
L08344f58:
    r0 = ext_08366008(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083450b4;
L08344f62:
    r0 = ext_083663e8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083450b4;
L08344f6c:
    r3 = 0x000F1F17u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = 0x000003E8u;
    }
    if ((fC && !fZ)) {
        r0 = 0x03DEu;
    }
    if ((!fC || fZ)) {
        r0 = r0 ? (r5 / r0) : 0;
    }
    r0 = r0 + 0x0000000Au;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r5 = 0x000F1B30u;
    }
    r0 = ext_08366508(r0, r1, r2, r3);
    r3 = 0x1422F658u;
    s0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x000003E8u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = ext_08366198(r0, r1, r2, r3);
    r1 = 0x1422F63Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r1 = 0x1422F630u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366408(r0, r1, r2, r3);
    r1 = 0x1422F644u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r1 = 0x1422F62Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r0 = ext_08366618(r0, r1, r2, r3);
    r2 = 0x1422F664u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = ext_083431a0(r0, r1, r2, r3);
    r0 = ext_08366998(r0, r1, r2, r3);
    r1 = 0x0000012Cu;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08345a88(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    s13 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x000003E8u;
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s15 = r2;
    s14 = _u32f((float)s15);
    s15 = _u32f(_f32(s14) / _f32(s13));
    s15 = (uint32_t)_f32(s15);
    r2 = s15;
    r1 = r3 ? (r2 / r3) : 0;
    r3 = r2 - r3 * r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r1;
    r1 = 0x1422F64Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = s15;
    r3 = r3 + r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = r2 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
L08345028:
    r9 = 0x1422F650u;
    r10 = 0x1422F630u;
    r11 = 0x1422F640u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = r9;
    r0 = ext_083431a0(r0, r1, r2, r3);
    r1 = r10 + 0x00000004u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    r2 = r9 + 0x00000004u;
    r0 = ext_083431a0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9)) + 4);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r1;
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08345164;
L0834506e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r5;
L08345070:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    s0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000064u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0834517a;
L0834507a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x000003E8u;
    r0 = r3 ? (r1 / r3) : 0;
    r0 = r1 - r3 * r0;
    r3 = 0x1422F660u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r1 = r2;
    r0 = 0x000003E8u - r0;
L0834509c:
    r0 = ext_08366198(r0, r1, r2, r3);
    r3 = 0x0001869Fu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 + 0x00000001u;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    }
    r0 = ext_08366b28(r0, r1, r2, r3);
    goto L08344ee2;
L083450b4:
    r3 = 0x1422F67Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r5 = r3;
    }
    r3 = 0x04024650u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x000003E8u;
    r1 = r2 ? (r5 / r2) : 0;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r2 * r3;
    }
    r0 = ext_08345a24(r0, r1, r2, r3);
    r3 = 0x000003E8u;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    s0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366198(r0, r1, r2, r3);
    r1 = 0x1422F63Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r1 = 0x1422F630u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366408(r0, r1, r2, r3);
    r1 = 0x1422F644u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r1 = 0x1422F62Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08343148(r0, r1, r2, r3);
    r0 = ext_08366618(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = 0x1422F664u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = ext_083431a0(r0, r1, r2, r3);
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    s15 = _u32f((float)s15);
    r3 = 0x000003E8u;
    s15 = (uint32_t)_f32(s15);
    r2 = s15;
    r1 = r3 ? (r2 / r3) : 0;
    r3 = r2 - r3 * r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r1;
    r1 = 0x1422F648u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = s15;
    r3 = r3 + r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = r2 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000012Cu;
    r0 = ext_08345a88(r0, r1, r2, r3);
    r0 = ext_08345a24(r0, r1, r2, r3);
    goto L08345028;
L08345164:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000003E8u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08345070;
L0834516c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r2 - 0x000003E8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    goto L08345070;
L0834517a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r1 = r2;
    r0 = 0x000003E8u;
    goto L0834509c;
    return r0;
}
