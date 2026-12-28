//! S865 stock function at 0x08364e20 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0836/app_fn_08364e20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the first callee returns a block (null
//! on failure) sized from the first argument plus 0x1C;
//! the body then writes the 0x1C size header at offsets 0
//! and 18, clears ranges through the second callee, and
//! fills the remaining header fields before returning
//! the block.

#![no_std]

extern "C" {
    fn ext_08346e74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366578(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn alloc_and_init_block__08364e20(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses through the
    // callee-supplied block address: the unsafe boundary.
    unsafe {
        let p = ext_08346e74(a0.wrapping_add(0x1C), 1, a2, a3);
        if p == 0 {
            return 0;
        }
        ext_08366578(p, 0, 0x14, a3);
        core::ptr::write_volatile(p as *mut u16, 0x1C);
        core::ptr::write_volatile((p as *mut u8).add(18) as *mut u16, 0x1C);
        ext_08366578(p.wrapping_add(0x18), 0, 4, 0x1C);
        core::ptr::write_volatile((p as *mut u8).add(8) as *mut u16, 0);
        core::ptr::write_volatile((p as *mut u8).add(16) as *mut u16, a0 as u16);
        core::ptr::write_volatile((p as *mut u8).add(12), 2);
        p
    }
}
