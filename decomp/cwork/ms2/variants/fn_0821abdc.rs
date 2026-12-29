//! S865 stock function at 0x0821abdc — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0821/app_fn_0821abdc.c`.
//!
//! What it does (traced from the body): a chained lookup
//! with a single error return, 0x03FFFFF1, on every failed
//! step. A first callee's result feeds a second; a null
//! first result fails. The byte at result + 8 must be at
//! most 0x0B and must select a set bit in 0xA0B (tested via
//! the shifted word's sign, and the shifted word itself is
//! forwarded). A third callee must return nonzero, then a
//! fourth runs and the function returns 0. All four
//! arguments are forwarded to the first two callees.

#![no_std]

extern "C" {
    fn ext_0821a1f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821a27a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821af54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082221a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821abdc(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // FFI calls: the unsafe boundary, as in the C. The
    // chain binds each ext_ name to the stock callee.
    let (handle, derived) = unsafe {
        let handle = ext_082221a8(word0, word1, word2, word3);
        let derived = ext_0821a1f0(handle, word1, word2, word3);
        (handle, derived)
    };
    if handle == 0 {
        return 0x03FFFFF1;
    }
    // Volatile read of the handle's index byte: the unsafe
    // boundary.
    let index = unsafe { core::ptr::read_volatile(handle.wrapping_add(8) as *const u8) } as u32;
    if index > 0x0B {
        return 0x03FFFFF1;
    }
    // The shifted word is the C's bit test on (0xA0B >>
    // index); index is at most 0x0B past the guard, so the
    // shifts are in range.
    let bit = (0x0A0Bu32 >> index) & 1;
    if bit == 0 {
        return 0x03FFFFF1;
    }
    let shifted = bit << 0x1F;
    // FFI calls carrying the shifted word: the unsafe
    // boundary.
    let third = unsafe { ext_0821a27a(derived, handle, index, shifted) };
    if third == 0 {
        return 0x03FFFFF1;
    }
    // FFI final call: the unsafe boundary.
    unsafe {
        ext_0821af54(derived, third, word0, shifted);
    }
    0
}
