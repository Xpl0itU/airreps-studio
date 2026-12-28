//! S865 stock function at 0x082cc010 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082cc010.c`.
//!
//! What it does (traced from the body): when the gate
//! byte at out_block + 808 is 1, mirrors it to +809,
//! derives a byte from the record (the byte at
//! record + halfword(record), shifted right 1) into
//! out_block + 811, and — when that byte exceeds 0x7B —
//! also reads the byte past the record end
//! (record + halfword + 1) into out_block + 812 and
//! returns the end pointer; otherwise returns `record`.
//! With the gate byte unset it returns `record` at once.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082cc010(record: u32, out_block: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile accesses: the unsafe boundary.
    unsafe {
        let gate = core::ptr::read_volatile(out_block.wrapping_add(808) as *const u8) as u32;
        if gate != 1 {
            return record;
        }
        core::ptr::write_volatile(out_block.wrapping_add(809) as *mut u8, gate as u8);
        let offset = core::ptr::read_volatile(record as *const u16) as u32;
        let derived = (core::ptr::read_volatile(offset.wrapping_add(record) as *const u8) as u32) >> 1;
        core::ptr::write_volatile(out_block.wrapping_add(811) as *mut u8, derived as u8);
        let mut result = record;
        let mut tail: u32 = 0;
        if derived > 0x7B {
            result = record.wrapping_add(
                core::ptr::read_volatile(record as *const u16) as u32,
            );
            tail = core::ptr::read_volatile(result.wrapping_add(1) as *const u8) as u32;
        }
        core::ptr::write_volatile(out_block.wrapping_add(812) as *mut u8, tail as u8);
        result
    }
}
