//! S865 stock function at 0x08288c94 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_08288c94.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP AT-command send as rendered, register-faithful per path: a null channel returns the error sentinel 0x03FFFFF1; a +28 byte of 1 packs the second argument and length into a stack struct and queues through 0x0828C988; a +88 byte above 1 with a +68 byte whose double decrement exceeds 1 builds the command through 0x0827BCEC/0x0827BD10 (a zero build returns 0x03FFFFF2), copies it through 0x08309DE0, appends 0x0D, logs through 0x081FC270 and sends through 0x08285D08; the remaining shapes log and return the sentinel. Every path that reaches it ends with the 0x082832EC tail call carrying the registers the render holds at that point.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte, write_frame_halfword, write_frame_word};

extern "C" {
    fn ext_081fc270(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827bcec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827bd10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285d08(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828c988(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08288c94(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 == 0 {
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832d0(a0, a1, a2, a3) };
    let field28 = read_byte(a0 + 28);
    // The render's stack struct at its frame base: two
    // words zeroed up front, then (on the queue path) the
    // second argument stored as a word and the length as
    // a halfword. MaybeUninit + explicit writes per v2.
    let mut frame = core::mem::MaybeUninit::<[u8; 16]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    write_frame_word(frame_ptr, 0, 0);
    write_frame_word(frame_ptr, 4, 0);
    if field28 == 1 {
        write_frame_word(frame_ptr, 0, a1);
        write_frame_halfword(frame_ptr, 4, a2 as u16);
        let frame_arg = frame_ptr as u32;
        // SAFETY: FFI call to the chain-bound callee.
        let queued = unsafe { ext_0828c988(a0, 2, frame_arg, field28) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(queued, 2, frame_arg, field28) };
        return queued;
    }
    let field88 = read_byte(a0 + 88);
    if field88 <= 1 {
        // SAFETY: FFI call to the chain-bound callee.
        let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x06030504, 0, field88) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(logged, 0x06030504, 0, field88) };
        return 0x03FFFFF1;
    }
    let field68 = read_byte(a0 + 68);
    let tail = field68.wrapping_sub(1).wrapping_sub(1);
    if tail <= 1 {
        // SAFETY: FFI call to the chain-bound callee.
        let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x06030C3A, 0, tail) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(logged, 0x06030C3A, 0, tail) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let built = unsafe { ext_0827bcec(a2 + 6, a1, 0, tail) };
    let buffer = built.wrapping_add(4);
    // SAFETY: FFI call to the chain-bound callee.
    let checked = unsafe { ext_0827bd10(buffer, a1, 0, tail) };
    if checked == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(checked, a1, 0, tail) };
        return 0x03FFFFF2;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_08309de0(buffer, a1, a2, tail) };
    write_byte(buffer + a2, 0x0D);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc270(0x0832D44C, 0x0832D420, a0, a2) };
    let length = a2.wrapping_add(1) & 0xFFFF;
    // SAFETY: FFI call to the chain-bound callee.
    let sent = unsafe { ext_08285d08(a0, buffer, length, a2) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(sent, buffer, length, a2) };
    sent
}
