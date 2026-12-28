//! S865 stock function at 0x0834460e — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ3 readability rewrite in
//! `src/app/0834/app_fn_0834460e.c`.
//!
//! What it does (traced from the body): the caller's
//! buffer holds a ring head byte at +0 and the next-slot
//! byte at +1. If the two are equal the ring is untouched
//! and the result is !2. Otherwise the head advances by
//! the count the C's IT-arm arithmetic derives from
//! (0 - (head + 1)) — reproduced operation for operation
//! below — the new head byte is stored back, and when
//! `out` is non-null the word at buffer + head*4 + 4 is
//! copied to *out. Returns the count, or -1 for a null
//! buffer.

#![no_std]

#[no_mangle]
pub extern "C" fn ring_buffer_advance_count__0834460e(buffer: u32, out: u32, _unused2: u32, _unused3: u32) -> u32 {
    if buffer == 0 {
        return 0xFFFFFFFF;
    }
    // Volatile accesses over the caller-supplied buffer:
    // the unsafe boundary.
    unsafe {
        let head = core::ptr::read_volatile(buffer as *const u8) as u32;
        let next = core::ptr::read_volatile((buffer as *mut u8).add(1)) as u32;
        if next == head {
            return !2;
        }
        let stepped = head.wrapping_add(1);
        let neg = 0u32.wrapping_sub(stepped);
        let mut count = stepped & 0x1F;
        if (neg as i32) >= 0 {
            count = 0u32.wrapping_sub(neg & 0x1F);
        }
        count &= 0xFF;
        if out != 0 {
            let slot = buffer.wrapping_add(head << 2);
            let word = core::ptr::read_volatile((slot as *mut u8).add(4) as *const u32);
            core::ptr::write_volatile(out as *mut u32, word);
        }
        core::ptr::write_volatile(buffer as *mut u8, count as u8);
        count
    }
}
