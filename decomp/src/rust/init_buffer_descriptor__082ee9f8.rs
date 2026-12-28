//! S865 stock function at 0x082ee9f8 — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ2 readability rewrite in
//! `src/app/082e/app_fn_082ee9f8.c`.
//!
//! What it does (traced from the body): when both pointer
//! arguments are non-null and word-aligned, writes a fixed
//! descriptor into the block: halfwords 0xFFFF and 2 at +0
//! and +2, a self-relative pointer (block + 0x68) at +8,
//! the second argument at +12, and zeroed words at
//! +16..+28. Returns the block, or 0 on a bad argument.

#![no_std]

#[no_mangle]
pub extern "C" fn init_buffer_descriptor__082ee9f8(block: u32, peer: u32, _unused2: u32, _unused3: u32) -> u32 {
    if block == 0 || (block & 3) != 0 || peer == 0 || (peer & 3) != 0 {
        return 0;
    }
    // Volatile writes over the caller-supplied block:
    // the unsafe boundary.
    unsafe {
        let d = block as *mut u8;
        core::ptr::write_volatile(d as *mut u16, 0xFFFF);
        core::ptr::write_volatile(d.add(2) as *mut u16, 2);
        core::ptr::write_volatile(d.add(8) as *mut u32, block.wrapping_add(0x68));
        core::ptr::write_volatile(d.add(12) as *mut u32, peer);
        core::ptr::write_volatile(d.add(16) as *mut u32, 0);
        core::ptr::write_volatile(d.add(20) as *mut u32, 0);
        core::ptr::write_volatile(d.add(24) as *mut u32, 0);
    }
    block
}
