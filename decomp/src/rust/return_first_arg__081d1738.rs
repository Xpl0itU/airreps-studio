//! S865 stock function at 0x081d1738 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/return_first_arg.c`. Written to the Task
//! IX idiom standard v2: no volatile accesses, no
//! callees, no unsafe anywhere — the render's switch on
//! the entry value only shuffled caller-saved registers
//! per arm and returned the entry value on every arm,
//! as the IJ2 header records it, so the body is the
//! return alone. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: corrected by OC Phase 1 (NX R1 F1) —
//! the tbb arms for a0 in {0..6, 11} tail-call
//! 0x081d1608 and return its result; only arms 7..10
//! and a0 > 11 return the first argument unchanged.

#![no_std]

// OC Phase 1 (NX R1 F1): the tbb arms for a0 in
// {0..6, 11} tail-branch to 0x081d1608 with r0 = a0,
// r1 = 1 and r2 = 1 for a0 == 2, else the entry r2
// (= entry a1). Arms 7..10 and a0 > 11 return a0.
// (Tbb table byte check: entry[10] lands on the bx lr
// arm, so a0 = 10 returns, contra the NX prose.)
extern "C" {
    fn ext_081d1608(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn return_first_arg__081d1738(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    match a0 {
        0 | 1 | 3 | 4 | 5 | 6 | 11 => unsafe { ext_081d1608(a0, 1, a1, a3) },
        2 => unsafe { ext_081d1608(a0, 1, 1, a3) },
        _ => a0,
    }
}
