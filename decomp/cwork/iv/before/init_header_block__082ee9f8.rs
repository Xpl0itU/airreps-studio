//! S865 stock function at 0x082ee9f8 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082e/app_fn_082ee9f8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: after checking both pointer arguments
//! are non-null and word-aligned, the body writes a
//! fixed header into the block at the first argument
//! (0xFFFF and 2 halfwords, a self-relative pointer at
//! +8, the second argument at +12, zeroed words) and
//! returns the block.

#![no_std]

#[no_mangle]
pub extern "C" fn init_header_block__082ee9f8(block: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    if block == 0 || (block & 3) != 0 || a1 == 0 || (a1 & 3) != 0 {
        return 0;
    }
    // Volatile writes over the caller-supplied block:
    // the unsafe boundary.
    unsafe {
        let d = block as *mut u8;
        core::ptr::write_volatile(d as *mut u16, 0xFFFF);
        core::ptr::write_volatile(d.add(2) as *mut u16, 2);
        core::ptr::write_volatile(d.add(8) as *mut u32, block.wrapping_add(0x68));
        core::ptr::write_volatile(d.add(12) as *mut u32, a1);
        core::ptr::write_volatile(d.add(16) as *mut u32, 0);
        core::ptr::write_volatile(d.add(20) as *mut u32, 0);
        core::ptr::write_volatile(d.add(24) as *mut u32, 0);
    }
    block
}
