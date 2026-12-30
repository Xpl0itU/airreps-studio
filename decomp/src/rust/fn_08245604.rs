//! S865 stock function at 0x08245604 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0824/app_fn_08245604.c`.
//!
//! What it does (traced from the body): forwards three of
//! the record's bytes to callees in a fixed sequence — the
//! byte at +162 to a first callee (with arguments 2 and 3),
//! the byte at +163 and the byte at +0 to a second, and a
//! constant 1 with the second argument to a third — and
//! returns 0.

#![no_std]

extern "C" {
    fn ext_08244bec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08244c20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08244e84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08244f34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08245604(record: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // Volatile byte reads through the caller's record and
    // the FFI calls, in the C's order: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        ext_08244e84(
            0,
            core::ptr::read_volatile(record.wrapping_add(162) as *const u8) as u32,
            word2,
            word3,
        );
        ext_08244f34(
            0,
            core::ptr::read_volatile(record.wrapping_add(163) as *const u8) as u32,
            0,
            core::ptr::read_volatile(record as *const u8) as u32,
        );
        ext_08244c20(0, 1, word1, 0);
        ext_08244bec(0, 1, word1, 0)
    }
}
