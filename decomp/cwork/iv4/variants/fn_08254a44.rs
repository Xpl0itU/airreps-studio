//! S865 stock function at 0x08254a44 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_08254a44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (each FFI call in
//! its own scoped block, control flow in safe code).
//!
//! Understanding: partial — the call script is fully
//! traced (four callees run in sequence with the same
//! constant tag arguments; the third callee's result is
//! booleanised and negated into the return value), but
//! what the sequence accomplishes is not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08218f24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235a94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08253258(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The constant tag argument every callee receives.
const TAG: u32 = 0x060AFB4F;

#[no_mangle]
pub extern "C" fn fn_08254a44(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI calls only: each is its own scoped block.
    unsafe { ext_08309e10(0x08339008, TAG, 1, value) };
    unsafe { ext_08218f24(value, TAG, 1, value) };
    let third = unsafe { ext_08235a94(value, TAG, 1, value) };
    unsafe { ext_08253258(value, TAG, 1, value) };
    0u32.wrapping_sub(if third != 0 { 1 } else { 0 })
}
