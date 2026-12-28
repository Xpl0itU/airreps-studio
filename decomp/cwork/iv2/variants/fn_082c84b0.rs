//! S865 stock function at 0x082c84b0 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/082c/app_fn_082c84b0.c`.
//!
//! What it does (traced from the body): reports the record
//! byte at +0 through a first callee, then re-reads it: if
//! nonzero, a second callee runs with fixed arguments and
//! the function returns 0. Otherwise it takes the word at
//! 0x14242DCC plus 0x334 and the record byte at +1 OR'd
//! with 0xFE into a lookup callee; a null lookup returns
//! 0, otherwise the lookup result is forwarded to a final
//! callee and the function returns 2. Only the first
//! argument is used.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d261e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082c84b0(rec: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile read of the record's first byte and the
    // reporting call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        let first = core::ptr::read_volatile(rec as *const u8) as u32;
        ext_081fd344(0, 0x060C8C8C, 1, first);
    }
    // Volatile re-read of the record's first byte: the
    // unsafe boundary.
    let second = unsafe { core::ptr::read_volatile(rec as *const u8) } as u32;
    if second != 0 {
        // FFI call on the nonzero path: the unsafe
        // boundary.
        unsafe {
            ext_08267dd4(0x0832E881, 0x0832FF87, 0x23BF, second);
        }
        return 0;
    }
    // Volatile reads of the fixed base word and the
    // record's second byte: the unsafe boundary.
    let (base, masked) = unsafe {
        let base = core::ptr::read_volatile(0x14242DCC as *const u32);
        let masked = (core::ptr::read_volatile(rec.wrapping_add(1) as *const u8) as u32) | 0xFE;
        (base, masked)
    };
    // FFI lookup call: the unsafe boundary.
    let found = unsafe { ext_082d261e(base.wrapping_add(0x334), masked, 0x18, 1) };
    if found == 0 {
        return 0;
    }
    // FFI forwarding call: the unsafe boundary.
    unsafe {
        ext_08309150(found, masked, 0x18, 1);
    }
    2
}
