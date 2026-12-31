//! S865 stock function at 0x081d7460 — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/081d/app_fn_081d7460.c`. Written to the Task
//! IX idiom standard v2: a straight-line sequence of
//! constant-argument calls, each in its own unsafe
//! block. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the shape is fully traced
//! (four calls with constant arguments in a fixed
//! order, the entry arguments unused), but what the
//! sequence initialises is not established, so the
//! entry keeps its fn_ name.
//! OZ Phase 1-C (asm audit finding, checklist item
//! (a)): stock has no return — its sole exit is a tail
//! branch to 0x081D9C3C (pop.w {r3, lr} at 0x081d748e,
//! b.w at 0x081d7492) with r0 = the last call's result.
//! That block zeroes fields of the r0 record and
//! continues into a final 0x081D9428 call whose result
//! is the function's result; r1..r3 at the tail entry
//! are dead, so 0 is passed for them.

#![no_std]

extern "C" {
    fn ext_081d9428(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d9bac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d9c3c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e0c2c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d7460(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    unsafe { ext_081d9428(0x2503, 0, 0, 1) };
    unsafe { ext_081d9428(0x0501, 0, 0, 1) };
    unsafe { ext_081e0c2c(0x16, 0, 0, 1) };
    let res = unsafe { ext_081d9bac(5, 0, 0, 1) };
    unsafe { ext_081d9c3c(res, 0, 0, 0) }
}
