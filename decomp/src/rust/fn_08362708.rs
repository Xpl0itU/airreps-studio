//! S865 stock function at 0x08362708 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0836/app_fn_08362708.c`.
//!
//! What it does (traced from the body): a fixed sequence
//! over the record the first argument points at and the
//! sub-object pointer at record + 4, with the constant
//! 0x100D threaded through every call. It increments the
//! counter byte at 0x04025B98 + 0x100D, sets byte 1 at
//! sub + 15, runs two callees, clears the byte at
//! 0x04025B98 + 184, runs a callee on record + 0x11C, feeds
//! the record's first byte to a callee, re-reads that byte
//! for the final callee, clears the halfword at
//! record + 50, and returns the final callee's result.
//! Arguments 2 and 3 are unused; the second is forwarded.

#![no_std]

extern "C" {
    fn ext_0834b45c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835f008(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08361ca4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08362d14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08364cc4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08362708(record: u32, word1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile counter increment at the fixed base: the
    // unsafe boundary, as in the C.
    let counter_addr = 0x04025B98u32.wrapping_add(0x100D);
    unsafe {
        let counter = core::ptr::read_volatile(counter_addr as *const u8);
        core::ptr::write_volatile(counter_addr as *mut u8, counter.wrapping_add(1));
    }
    // Volatile read of the sub-object pointer and the flag
    // store into it: the unsafe boundary.
    let sub = unsafe {
        let sub = core::ptr::read_volatile(record.wrapping_add(4) as *const u32);
        core::ptr::write_volatile(sub.wrapping_add(15) as *mut u8, 1);
        sub
    };
    // FFI calls and the fixed byte clear, in the C's order:
    // the unsafe boundary. The chain binds each ext_ name
    // to the stock callee.
    unsafe {
        ext_08362d14(record, word1, 0x100D, sub);
        core::ptr::write_volatile(0x04025B98u32.wrapping_add(184) as *mut u8, 0);
        ext_0835f008(record, word1, 0x100D, sub);
        ext_08364cc4(record.wrapping_add(0x11C), 0x0A, 0x100D, sub);
    }
    // Volatile read of the record's first byte: the unsafe
    // boundary.
    let first_byte = unsafe { core::ptr::read_volatile(record as *const u8) } as u32;
    // FFI call carrying the first byte: the unsafe
    // boundary.
    unsafe {
        ext_08361ca4(0x01, first_byte, 0x100D, sub);
    }
    // Volatile re-read of the first byte and the final
    // call: the unsafe boundary.
    let result = unsafe {
        let reread = core::ptr::read_volatile(record as *const u8) as u32;
        ext_0834b45c(reread, first_byte, 0x100D, sub)
    };
    // Volatile halfword clear in the record: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(record.wrapping_add(50) as *mut u16, 0);
    }
    result
}
