//! S865 stock function at 0x082a9d28 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/082a/app_fn_082a9d28.c`.
//!
//! What it does (traced from the body): looks up an entry
//! with a first callee (tag 0x204B, the second argument,
//! and the context). A null result returns 1. Otherwise it
//! derives the entry's end from the halfword at the entry,
//! asks a second callee for a field value keyed by the
//! fixed tag byte at 0x1420892F, stores that value's low
//! byte at entry + 7 and zero at entry + 6, then runs two
//! forwarding callees and returns 0. The first argument is
//! forwarded to the third callee; argument 1 is unused.

#![no_std]

extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b9894(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a9d28(handle: u32, _unused1: u32, group: u32, ctx: u32) -> u32 {
    // FFI lookup call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    let entry = unsafe { ext_082abdb2(0x204B, 0x03, group, ctx) };
    if entry == 0 {
        return 1;
    }
    // Volatile reads of the entry's length halfword and
    // the fixed tag byte: the unsafe boundary.
    let (entry_end, tag) = unsafe {
        (
            entry.wrapping_add(core::ptr::read_volatile(entry as *const u16) as u32),
            core::ptr::read_volatile(0x1420892F as *const u8) as u32,
        )
    };
    // FFI field call: the unsafe boundary.
    let field = unsafe { ext_082b9894(tag, 0x03, group, 0x1420892F) };
    // Volatile stores into the entry's tail bytes: the
    // unsafe boundary.
    unsafe {
        core::ptr::write_volatile(entry_end.wrapping_add(7) as *mut u8, field as u8);
        core::ptr::write_volatile(entry_end.wrapping_add(6) as *mut u8, 0);
    }
    // FFI forwarding calls: the unsafe boundary.
    unsafe {
        ext_08309150(handle, 0x03, group, 0x1420892F);
        ext_082abc2c(entry, 0x03, group, 0x1420892F);
    }
    0
}
