//! S865 stock function at 0x082b2c50 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/082b/app_fn_082b2c50.c`.
//!
//! What it does (traced from the body): searches up to
//! eight table slots for a match against the six bytes at
//! the first argument. The slot mask is the word at
//! 0xB0010000 + 752; slots whose bit is clear are skipped.
//! For each live slot it assembles three values from the
//! bytes in the C's read order (lo from bytes 0,1,2; mid
//! from bytes 3,4; hi = mid with byte 5 in bits 16..) and
//! asks a callee at base + 0x30 * i + 0x10 (base = the word
//! at 0x14242C4C) with (hi, third argument, mid). If the
//! callee's result equals lo, the slot index is returned;
//! after eight slots it returns 0xFF. Arguments 1 and 3
//! are unused.

#![no_std]

extern "C" {
    fn ext_08309c00(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b2c50(bytes: u32, _unused1: u32, key: u32, _unused3: u32) -> u32 {
    // Volatile reads of the fixed slot mask and table
    // base: the unsafe boundary, as in the C.
    let (mask, base) = unsafe {
        (
            core::ptr::read_volatile((0xB0010000u32 + 752) as *const u32),
            core::ptr::read_volatile(0x14242C4C as *const u32),
        )
    };
    for i in 0..8u32 {
        let bit = 1u32 << (i & 0xFF);
        if (bit & mask) == 0 {
            continue;
        }
        // Volatile byte reads through the caller's pointer,
        // in the C's read order, and the slot call: the
        // unsafe boundary.
        let matched = unsafe {
            let b0 = core::ptr::read_volatile(bytes as *const u8) as u32;
            let b1 = core::ptr::read_volatile(bytes.wrapping_add(1) as *const u8) as u32;
            let b4 = core::ptr::read_volatile(bytes.wrapping_add(4) as *const u8) as u32;
            let b2 = core::ptr::read_volatile(bytes.wrapping_add(2) as *const u8) as u32;
            let b3 = core::ptr::read_volatile(bytes.wrapping_add(3) as *const u8) as u32;
            let b5 = core::ptr::read_volatile(bytes.wrapping_add(5) as *const u8) as u32;
            let lo = b0 | (b1 << 8) | (b2 << 16);
            let mid = b3 | (b4 << 8);
            let hi = mid | (b5 << 16);
            let probe = ext_08309c00(
                base.wrapping_add(0x30u32.wrapping_mul(i)).wrapping_add(0x10),
                hi,
                key,
                mid,
            );
            lo == probe
        };
        if matched {
            return i & 0xFF;
        }
    }
    0xFF
}
