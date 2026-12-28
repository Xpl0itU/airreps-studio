//! S865 stock function at 0x082de130 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082d/app_fn_082de130.c`.
//!
//! What it does (traced from the body): the record's
//! first halfword is its length; the destination word is
//! read from record + len + 4 and filled from the
//! record's tail fields (0x14 halfword at +0, byte 2 at
//! +12, the tail halfword at +14, the tail byte at +13),
//! the same word is mirrored to the fixed block
//! 0x04297350 + 8, whose flag byte at +13 is masked with
//! !7 and whose +16/+18 fields are zeroed; a flag byte at
//! 0x04025B98 + 94 is set. Returns the end pointer.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082de130(record: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile accesses: the unsafe boundary. The end
    // pointer is returned, as in the C.
    unsafe {
        let len = core::ptr::read_volatile(record as *const u16) as u32;
        let end = record.wrapping_add(len);
        let dest = core::ptr::read_volatile(end.wrapping_add(4) as *const u32);
        core::ptr::write_volatile(dest as *mut u16, 0x14u16);
        core::ptr::write_volatile(dest.wrapping_add(12) as *mut u8, 2u8);
        core::ptr::write_volatile(
            dest.wrapping_add(14) as *mut u16,
            core::ptr::read_volatile(end.wrapping_add(2) as *const u16),
        );
        core::ptr::write_volatile(
            dest.wrapping_add(13) as *mut u8,
            core::ptr::read_volatile(end.wrapping_add(1) as *const u8),
        );
        const BLOCK: u32 = 0x04297350;
        core::ptr::write_volatile(
            BLOCK.wrapping_add(8) as *mut u32,
            core::ptr::read_volatile(end.wrapping_add(4) as *const u32),
        );
        let flags = core::ptr::read_volatile(BLOCK.wrapping_add(13) as *const u8) as u32;
        core::ptr::write_volatile(BLOCK.wrapping_add(13) as *mut u8, (flags & !7u32) as u8);
        core::ptr::write_volatile(BLOCK.wrapping_add(16) as *mut u16, 0u16);
        core::ptr::write_volatile(BLOCK.wrapping_add(18) as *mut u8, 0u8);
        core::ptr::write_volatile((0x04025B98 + 94) as *mut u8, 1u8);
        end
    }
}
