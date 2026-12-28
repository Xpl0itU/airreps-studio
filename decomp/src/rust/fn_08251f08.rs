//! S865 stock function at 0x08251f08 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_08251f08.c`. Written to the Task
//! IX idiom standard v2: each FFI call in its own unsafe
//! block, control flow in safe code, no memory accesses
//! of its own. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the flow is fully traced
//! (when both trailing arguments are nonzero, a callee
//! resolves the third against the fourth; a zero result
//! is logged and returns 0x03FFFFF1, otherwise a copy
//! callee moves the data; the closing call always runs
//! with the packed word a0 | (a1 << 16)), but the data's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08251f08(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a2 != 0 && a3 != 0 {
        let v = unsafe { ext_08309830(a3, a1, a2, a3) };
        if v == 0 {
            unsafe { ext_08309e10(0x08339008, 0x060AC9D0, 0, a3) };
            return 0x03FFFFF1;
        }
        unsafe { ext_08309de0(v, a2, a3, a3) };
    }
    unsafe { ext_0824079c(0, 2, 8, a0 | (a1 << 16)) };
    0
}
