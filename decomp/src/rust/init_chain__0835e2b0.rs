//! S865 stock function at 0x0835e2b0 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_0835e2b0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (each FFI call its
//! own scoped block, control flow in safe code).
//!
//! Understanding: full (mechanics) — an initialisation
//! chain: nine callees run in a fixed order, each
//! receiving the previous callee's result as its
//! first argument alongside the entry arguments, and
//! the word at 0x0402445C + 16 is returned.

#![no_std]

extern "C" {
    fn ext_0834b5e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834bbe0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834bb7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834d450(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834e8bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834ee48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835dffc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ef0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366038(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083668c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Result cell base; the returned word is at +16.
const RESULT_CELL: u32 = 0x0402445C;
const RESULT_OFF_16: u32 = 16;

/// Volatile word read at a raw address (the result
/// cell is a fixed address).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn init_chain__0835e2b0(seed: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let mut r = unsafe { ext_083668c8(seed, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0835dffc(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0835ef0c(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0834b5e0(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0834e8bc(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_08366038(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0834ee48(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0834d450(r, fwd1, fwd2, fwd3) };
    r = unsafe { ext_0834bb7c(r, fwd1, fwd2, fwd3) };
    // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.2): stock's sole
    // exit tail-calls the ring-buffer push 0x834bbe0 with
    // r0 = the register-block word; the port returned
    // that word and never performed the push. r1/r2/r3
    // at the tail are the entry arguments; the push
    // reads r0.
    unsafe { ext_0834bbe0(read_u32(RESULT_CELL + RESULT_OFF_16), fwd1, fwd2, fwd3) }
}
