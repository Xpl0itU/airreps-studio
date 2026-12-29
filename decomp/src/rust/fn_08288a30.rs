//! S865 stock function at 0x08288a30 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_08288a30.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP channel allocation as rendered, register-faithful per path: an existing registration (0x08285900 non-zero) logs and returns the error sentinel 0x03FFFFF1; a failed channel allocation (0x0828BC80 null) returns 0x03FFFFF2; a failed 0x081FD824 call frees the channel through 0x0828BC24 and returns the sentinel; on success it stores the channel at the first argument's word, registers it through 0x08285A08, and finishes through 0x0828B300/0x0828B130 with the result-dependent tail paths the render holds (success path returning 0, error paths returning the sentinel). Every path ends with the 0x082832EC tail call carrying the registers the render holds at that point.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_word};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd824(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281bd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283d60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285a08(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828b0ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828b130(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828b300(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bc24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bc80(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08288a30(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832d0(a0, a1, a2, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    let existing = unsafe { ext_08285900(a1, 0x08289FF5, a2, a3) };
    if existing != 0 {
        // SAFETY: FFI call to the chain-bound callee.
        let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x06030E93, 0, a3) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(logged, 0x06030E93, 0, a3) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let chan = unsafe { ext_0828bc80(existing, 0x08289FF5, a2, a3) };
    if chan == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(chan, 0x08289FF5, a2, a3) };
        return 0x03FFFFF2;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let started = unsafe { ext_081fd824(chan + 0x46, 0x08289FF5, a2, a3) };
    if started != 0 {
        // SAFETY: FFI call to the chain-bound callee.
        let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x06030E58, 1, started) };
        let _ = logged;
        // SAFETY: FFI call to the chain-bound callee.
        let freed = unsafe { ext_0828bc24(chan, 0x06030E58, 1, started) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(freed, 0x06030E58, 1, started) };
        return 0x03FFFFF1;
    }
    write_word(a0, chan);
    // SAFETY: FFI call to the chain-bound callee.
    let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x06030E1D, 1, chan) };
    let _ = logged;
    // SAFETY: FFI call to the chain-bound callee.
    let registered = unsafe { ext_08285a08(chan, a1, 0x08289FF5, chan) };
    if registered != 0 {
        // SAFETY: FFI call to the chain-bound callee.
        let freed = unsafe { ext_0828bc24(chan, 0x06030E1D, 1, chan) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(freed, 0x06030E1D, 1, chan) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828b300(chan, 1, 0x08289FF5, chan) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828b300(chan, 2, 0x08289FF5, chan) };
    // SAFETY: FFI call to the chain-bound callee.
    let state = unsafe { ext_0828b130(chan, a1, 0x08289FF5, chan) };
    let masked = state & !8;
    if masked == 0x03FFFFF2 {
        // SAFETY: FFI call to the chain-bound callee.
        let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x06030DD4, 1, chan) };
        let _ = logged;
        write_byte(chan + 68, 1);
        // SAFETY: FFI call to the chain-bound callee.
        let noted = unsafe { ext_08281bd8(chan + 0x3C, 0x06030DD4, 1, 1) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(noted, 0x06030DD4, 1, 1) };
        return 0;
    }
    if state == 0 || state == 0x03FFFFF9 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(state, a1, masked, 0x03FFFFF2) };
        return 0;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828b0ec(chan, a1, masked, 0x03FFFFF2) };
    // SAFETY: FFI call to the chain-bound callee.
    let dispatched = unsafe { ext_08283d60(a1, 0x08289DD1, masked, 0x03FFFFF2) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(dispatched, 0x08289DD1, masked, 0x03FFFFF2) };
    0x03FFFFF1
}
