//! S865 stock function at 0x081f9894 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/081f/app_fn_081f9894.c`.
//!
//! What it does (traced from the body): a first callee maps
//! the four arguments to an entry; null returns 0. A probe
//! callee runs on the entry. Three byte pairs are then
//! read from the entry: each odd byte, if nonzero, flags
//! its even partner with 0x80. The flagged bytes are
//! stored to the fixed block at 0x142313A8 — the first two
//! swap store order on the probe result — and a final
//! callee receives the probe result and the three flagged
//! bytes; its result is stored at block + 3 and returned.

#![no_std]

extern "C" {
    fn ext_081f9878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08225ed0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259824(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f9894(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // FFI lookup and probe calls: the unsafe boundary, as
    // in the C. The chain binds each ext_ name to the
    // stock callee.
    let entry = unsafe { ext_08259824(word0, word1, word2, word3) };
    if entry == 0 {
        return 0;
    }
    let probe = unsafe { ext_08225ed0(entry, word1, word2, word3) };
    // Volatile reads of the three byte pairs through the
    // caller's entry: the unsafe boundary. Each odd byte
    // flags its even partner with 0x80.
    let (pair0, pair2, pair4) = unsafe {
        let mut pair0 = core::ptr::read_volatile(entry as *const u8) as u32;
        if core::ptr::read_volatile(entry.wrapping_add(1) as *const u8) != 0 {
            pair0 |= 0x80;
        }
        let mut pair2 = core::ptr::read_volatile(entry.wrapping_add(2) as *const u8) as u32;
        if core::ptr::read_volatile(entry.wrapping_add(3) as *const u8) != 0 {
            pair2 |= 0x80;
        }
        let mut pair4 = core::ptr::read_volatile(entry.wrapping_add(4) as *const u8) as u32;
        if core::ptr::read_volatile(entry.wrapping_add(5) as *const u8) != 0 {
            pair4 |= 0x80;
        }
        (pair0, pair2, pair4)
    };
    // Volatile stores of the flagged bytes to the fixed
    // block; the first two flagged bytes swap store order
    // on the probe result, as in the C: the unsafe
    // boundary.
    unsafe {
        if probe == 0 {
            core::ptr::write_volatile(0x142313A8 as *mut u8, pair2 as u8);
            core::ptr::write_volatile((0x142313A8 + 1) as *mut u8, pair0 as u8);
        } else {
            core::ptr::write_volatile(0x142313A8 as *mut u8, pair0 as u8);
            core::ptr::write_volatile((0x142313A8 + 1) as *mut u8, pair2 as u8);
        }
        core::ptr::write_volatile((0x142313A8 + 2) as *mut u8, pair4 as u8);
    }
    // FFI final call and the store of its result: the
    // unsafe boundary.
    let result = unsafe { ext_081f9878(probe, pair4, pair2, pair0) };
    unsafe {
        core::ptr::write_volatile((0x142313A8 + 3) as *mut u8, result as u8);
    }
    result
}
