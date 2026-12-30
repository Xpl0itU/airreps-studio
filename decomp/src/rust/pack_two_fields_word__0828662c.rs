//! S865 stock function at 0x0828662c — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/0828/pack_two_fields_word__0828662c.c`.
//! Written to the Task IX idiom standard v2: the FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: full — the return value packs the
//! first argument's bits 8..23 (shifted up from its low
//! two bytes) and the second argument whole, under a
//! fixed tag in the top byte (0x2C); the first argument
//! is also reported through the log callee before the
//! packed word is returned.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282cb4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn pack_two_fields_word__0828662c(
    a0: u32,
    a1: u32,
    a2: u32,
    _a3: u32,
) -> u32 {
    let packed = ((0x00FF_FF00 & (a0 << 8)) | a1) | 0x2C00_0000;
    unsafe { ext_081fc2e4(0x0830F7BF, 0x06039CD1, 4, a0) };
    unsafe { ext_08282cb4(packed, a0, a2, 0x08286315) }
}
