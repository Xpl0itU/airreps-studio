//! S865 stock function at 0x0822ba44 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0822/app_fn_0822ba44.c`.
//!
//! What it does (traced from the body): computes a tag for
//! a final reporting call and returns the first argument.
//! When the third argument is zero, a warmup callee runs
//! first (its result is the C's discarded `saved`). A
//! probe callee decides the arm: on nonzero, a second
//! callee runs with all four arguments and the tag is the
//! first argument; on zero, the tag comes from the fixed
//! block at 0x142353B4 — 0x7F if the byte at +16 is zero,
//! otherwise the byte at +4 OR'd with 0x80, with the second
//! callee run on those values instead. The reporting
//! callee receives the tag last.

#![no_std]

extern "C" {
    fn ext_081ecc76(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b478(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b99c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b738(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0822ba44(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C computes `saved` on both arms and discards it;
    // the call on the word2 == 0 arm is observable and
    // stays. FFI call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let saved = if word2 != 0 {
        2
    } else {
        unsafe { ext_081ecc76(word0, word1, word2, word3) }
    };
    // FFI probe call: the unsafe boundary.
    let probe = unsafe { ext_0822b478(word0, word1, word2, word3) };
    let tag = if probe != 0 {
        // FFI call on the probe arm: the unsafe boundary.
        unsafe {
            ext_0822b99c(word0, word1, word2, word3);
        }
        word0
    } else {
        // Volatile read of the fixed block's byte at +16:
        // the unsafe boundary.
        let byte16 = unsafe { core::ptr::read_volatile((0x142353B4 + 16) as *const u8) } as u32;
        if byte16 == 0 {
            0x7F
        } else {
            // Volatile read of the byte at +4 and the FFI
            // call on those values: the unsafe boundary.
            let byte4 = unsafe { core::ptr::read_volatile((0x142353B4 + 4) as *const u8) } as u32;
            unsafe {
                ext_0822b99c(byte4, word1, byte16, 0x142353B4);
            }
            byte4 | 0x80
        }
    };
    // FFI reporting call carrying the tag: the unsafe
    // boundary.
    unsafe {
        ext_08309260(0x08339024, 0x06091672, 2, tag);
    }
    // P1-L5A: stock exits by tail call to 0x822b738 with
    // r0 = word0, r1 = saved, r2 = 2, r3 = tag (the target
    // reads r0/r1 only).
    unsafe { ext_0822b738(word0, saved, 2, tag) }
}
