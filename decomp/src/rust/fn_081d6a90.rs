//! S865 stock function at 0x081d6a90 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081d6a90.c`. Written to the Task
//! IX idiom standard v2: a straight chain of calls, each
//! in its own unsafe block, the running value in one
//! local. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the shape is fully traced
//! (a chain of 27 calls, each receiving the previous
//! call's result as its first argument and the entry
//! a1/a2/a3 unchanged in the rest; the last result is
//! returned), but what the stages compute is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081d1ee0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4e2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4e88(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4eb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4efc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d54e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5630(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d568c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d575c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d57d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5808(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5868(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d58a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d58fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5904(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d596a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d59a2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d59cc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5a80(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5b34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5be8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5cf0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5d74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5dac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5eb8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d5fac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d695c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d6a4c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d6a90(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut v = a0;
    v = unsafe { ext_081d4e2c(v, a1, a2, a3) };
    v = unsafe { ext_081d4e88(v, a1, a2, a3) };
    v = unsafe { ext_081d4eb0(v, a1, a2, a3) };
    v = unsafe { ext_081d1ee0(v, a1, a2, a3) };
    v = unsafe { ext_081d54e4(v, a1, a2, a3) };
    v = unsafe { ext_081d4efc(v, a1, a2, a3) };
    v = unsafe { ext_081d5630(v, a1, a2, a3) };
    v = unsafe { ext_081d5fac(v, a1, a2, a3) };
    v = unsafe { ext_081d695c(v, a1, a2, a3) };
    v = unsafe { ext_081d568c(v, a1, a2, a3) };
    v = unsafe { ext_081d5cf0(v, a1, a2, a3) };
    v = unsafe { ext_081d5d74(v, a1, a2, a3) };
    v = unsafe { ext_081d5868(v, a1, a2, a3) };
    v = unsafe { ext_081d575c(v, a1, a2, a3) };
    v = unsafe { ext_081d57d0(v, a1, a2, a3) };
    v = unsafe { ext_081d5808(v, a1, a2, a3) };
    v = unsafe { ext_081d58a8(v, a1, a2, a3) };
    v = unsafe { ext_081d5904(v, a1, a2, a3) };
    v = unsafe { ext_081d58fc(v, a1, a2, a3) };
    v = unsafe { ext_081d596a(v, a1, a2, a3) };
    v = unsafe { ext_081d59a2(v, a1, a2, a3) };
    v = unsafe { ext_081d59cc(v, a1, a2, a3) };
    v = unsafe { ext_081d5a80(v, a1, a2, a3) };
    v = unsafe { ext_081d5b34(v, a1, a2, a3) };
    v = unsafe { ext_081d5be8(v, a1, a2, a3) };
    v = unsafe { ext_081d5dac(v, a1, a2, a3) };
    v = unsafe { ext_081d5eb8(v, a1, a2, a3) };
    // P1-L5A: stock exits by tail call to 0x81d6a4c with
    // r0 = v, r1 = a1, r2 = a2, r3 = restored entry a3.
    unsafe { ext_081d6a4c(v, a1, a2, a3) }
}
