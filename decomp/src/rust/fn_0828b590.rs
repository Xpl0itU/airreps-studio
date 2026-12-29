//! S865 stock function at 0x0828b590 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828b590.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP AT init helper as rendered: a +88 byte whose value minus 8 exceeds 1 (unsigned) returns the error sentinel 0x03FFFFF1; otherwise it derives a command through 0x0828BD3C, logs through 0x081FC2E4, returns the sentinel for a zero derivation, and otherwise generates the command through 0x08289248 into a stack buffer, queues it through 0x081FC270, and sends it through 0x08288C94 (returning 0 when the generate step returned zero). The stack buffer is a local frame whose first word the render writes before each use, exactly as ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_frame_word};

extern "C" {
    fn ext_081fc270(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08289248(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bd3c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828b590(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    let field = read_byte(a0 + 88);
    let shifted = field.wrapping_sub(8);
    if shifted > 1 {
        return 0x03FFFFF1;
    }
    let tail = shifted.wrapping_sub(1);
    let flag = read_byte(a0 + 82);
    // SAFETY: FFI call to the chain-bound callee.
    let derived = unsafe { ext_0828bd3c(flag, a0 + 0x46, a2, tail) };
    // The render's stack buffer: the word at its base is
    // written before each pointer use; the callee-facing
    // pointer is base + 12. MaybeUninit + write-every-
    // element-before-use per the v2 standard.
    let mut frame = core::mem::MaybeUninit::<[u8; 16]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    write_frame_word(frame_ptr, 0, derived);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0832D44F, 0x06030046, 2, a0) };
    if derived == 0 {
        return 0x03FFFFF1;
    }
    let frame_arg = (frame_ptr as u32) + 12;
    // SAFETY: FFI call to the chain-bound callee.
    let generated = unsafe { ext_08289248(a0, frame_arg, derived, tail) };
    write_frame_word(frame_ptr, 0, derived);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc270(0x0832D44C, 0x0832DA11, a0, generated) };
    if generated == 0 {
        return generated;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_08288c94(a0, frame_arg, generated & 0xFFFF, generated) }
}
