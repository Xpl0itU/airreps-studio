//! S865 stock function at 0x08240a0c — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0824/app_fn_08240a0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a fallback chain: the first callee's
//! nonzero result wins, then the second callee's,
//! otherwise a third callee runs and a fourth is
//! called with the word at 0x1423A414 and the second
//! callee's zero result), but the chain's purpose is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08240890(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825b42c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825b850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08240a0c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile read of the fixed
    // cell: the unsafe boundary.
    unsafe {
        let first = ext_0825b850(a0, a1, a2, a3);
        if first != 0 {
            return first;
        }
        let second = ext_0825b42c(0, a1, a2, a3);
        if second != 0 {
            return second;
        }
        ext_08240890(1, a1, a2, a3);
        let w = core::ptr::read_volatile(0x1423A414 as *const u32);
        ext_08309850(w, 4, 0x96, second)
    }
}
