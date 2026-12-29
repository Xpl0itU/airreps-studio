//! S865 stock function at 0x08294ecc — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/0829/app_fn_08294ecc.c`.
//!
//! What it does (traced from the body): queries the lookup
//! helper with `key`; a non-zero result is scaled by the
//! C's signed halfword multiply (9 * (int16)result + 1),
//! the scaled value is logged through the trace helper,
//! and returned (0 when the lookup found nothing).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285974(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08294ecc(key: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // FFI calls are the unsafe boundary.
    let found = unsafe { ext_08285974(0, key, 0x082947F5, ctx) };
    // The C's signed halfword multiply: 9 * (int16)found + 1,
    // as an if-expression (MS-G restatement; same values).
    let scaled: u32 = if found != 0 {
        (9i32 * ((found & 0xFFFF) as u16 as i16 as i32) + 1) as u32
    } else {
        0
    };
    // FFI call: the unsafe boundary.
    unsafe {
        ext_081fc2e4(0x0830F7C8, 0x0602A008, 1, scaled);
    }
    scaled
}
