//! S865 stock function at 0x0835e2b0 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_0835e2b0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — an initialisation
//! chain: nine callees run in a fixed order, each
//! receiving the previous callee's result as its
//! first argument alongside the entry arguments, and
//! the word at 0x0402445C + 16 is returned.

#![no_std]

extern "C" {
    fn ext_0834b5e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834bb7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834d450(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834e8bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834ee48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835dffc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ef0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366038(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083668c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Result cell read at the end of the chain.
const RESULT_CELL: u32 = 0x0402445C;

#[no_mangle]
pub extern "C" fn init_chain__0835e2b0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile read of the result
    // cell: the unsafe boundary.
    unsafe {
        let mut r = ext_083668c8(a0, a1, a2, a3);
        r = ext_0835dffc(r, a1, a2, a3);
        r = ext_0835ef0c(r, a1, a2, a3);
        r = ext_0834b5e0(r, a1, a2, a3);
        r = ext_0834e8bc(r, a1, a2, a3);
        r = ext_08366038(r, a1, a2, a3);
        r = ext_0834ee48(r, a1, a2, a3);
        r = ext_0834d450(r, a1, a2, a3);
        r = ext_0834bb7c(r, a1, a2, a3);
        core::ptr::read_volatile((RESULT_CELL as *const u8).add(16) as *const u32)
    }
}
