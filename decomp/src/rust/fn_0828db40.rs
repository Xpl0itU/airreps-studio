//! S865 stock function at 0x0828db40 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828db40.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP/AVDTP handler as rendered, register-faithful per path: it logs the channel through 0x081FC310 (the +156/+157 bytes are first staged in a stack buffer whose +12 tail is later handed to 0x0828D8C8), probes through 0x0828F2D0, and on a zero probe with a non-zero +36 word resolves through 0x0827A028 and dispatches through 0x0828D8C8, returning its result; on the other branch a +156 byte of 2 with a non-zero +36 word and a masked +157 byte of 3 runs 0x0828F63C, storing 0x13 at +157 and returning its result when it is 0 or 0x03FFFFF9; every other shape returns the error sentinel 0x03FFFFF1. Every path ends with the 0x082832EC tail call carrying the registers the render holds at that point.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_byte, write_frame_word};

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a028(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828d8c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f2d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f63c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828db40(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832d0(a0, a1, a2, a3) };
    // The render's stack buffer: the +156 byte is stored
    // as the word at its base and the +157 byte as the
    // word at +4; the callee-facing pointer is base + 12.
    let mut frame = core::mem::MaybeUninit::<[u8; 16]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    let field157 = read_byte(a0 + 157);
    write_frame_word(frame_ptr, 4, field157);
    let field156 = read_byte(a0 + 156);
    write_frame_word(frame_ptr, 0, field156);
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc310(0x0830F7CE, 0x06036137, 3, a0) };
    // SAFETY: FFI call to the chain-bound callee.
    let probed = unsafe { ext_0828f2d0(a0, 0x06036137, 3, a0) };
    if probed == 0 {
        let word36 = read_word(a0 + 36);
        if word36 != 0 {
            // SAFETY: FFI call to the chain-bound callee.
            let resolved = unsafe { ext_0827a028(a0, 0x06036137, 3, word36) };
            let hw140 = read_halfword_wide(a0 + 140);
            write_byte(a0 + 159, 1);
            let tag = if hw140 == 0 { 0x102 } else { hw140 };
            let field45 = read_byte(a0 + 45);
            let frame_arg = (frame_ptr as u32) + 12;
            // SAFETY: FFI call to the chain-bound callee.
            let dispatched = unsafe { ext_0828d8c8(frame_arg, resolved, field45, tag) };
            // SAFETY: FFI call to the chain-bound callee.
            unsafe { ext_082832ec(dispatched, resolved, field45, tag) };
            return dispatched;
        }
    }
    let field156b = read_byte(a0 + 156);
    if field156b == 2 {
        let word36b = read_word(a0 + 36);
        if word36b != 0 {
            let masked157 = read_byte(a0 + 157) & 0xEF;
            if masked157 == 3 {
                // SAFETY: FFI call to the chain-bound callee.
                let acted = unsafe { ext_0828f63c(a0, 0x06036137, 3, masked157) };
                if acted == 0 || acted == 0x03FFFFF9 {
                    if acted == 0 {
                        write_byte(a0 + 157, 0x13);
                    }
                    let tail3 = if acted == 0 { 0x13 } else { 0x03FFFFF9 };
                    // SAFETY: FFI call to the chain-bound callee.
                    unsafe { ext_082832ec(acted, 0x06036137, 3, tail3) };
                    return acted;
                }
                // SAFETY: FFI call to the chain-bound callee.
                unsafe { ext_082832ec(acted, 0x06036137, 3, 0x03FFFFF9) };
                return acted;
            }
            // SAFETY: FFI call to the chain-bound callee.
            unsafe { ext_082832ec(probed, 0x06036137, 3, masked157) };
            return 0x03FFFFF1;
        }
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_082832ec(probed, 0x06036137, 3, word36b) };
        return 0x03FFFFF1;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_082832ec(probed, 0x06036137, 3, field156b) };
    0x03FFFFF1
}
