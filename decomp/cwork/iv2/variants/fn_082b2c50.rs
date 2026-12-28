//! S865 stock function at 0x082b2c50 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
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

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309c00(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_082b2c50(bytes: u32, _unused1: u32, key: u32, _unused3: u32) -> u32 {
    let mask = read_word(0xB0010000 + 752);
    let base = read_word(0x14242C4C);
    for i in 0..8u32 {
        let bit = 1u32 << (i & 0xFF);
        if (bit & mask) == 0 {
            continue;
        }
        // The six bytes, read in the C's order.
        let b0 = read_byte(bytes);
        let b1 = read_byte(bytes.wrapping_add(1));
        let b4 = read_byte(bytes.wrapping_add(4));
        let b2 = read_byte(bytes.wrapping_add(2));
        let b3 = read_byte(bytes.wrapping_add(3));
        let b5 = read_byte(bytes.wrapping_add(5));
        let lo = b0 | (b1 << 8) | (b2 << 16);
        let mid = b3 | (b4 << 8);
        let hi = mid | (b5 << 16);
        let probe = unsafe {
            ext_08309c00(
                base.wrapping_add(0x30u32.wrapping_mul(i)).wrapping_add(0x10),
                hi,
                key,
                mid,
            )
        };
        if lo == probe {
            return i & 0xFF;
        }
    }
    0xFF
}
