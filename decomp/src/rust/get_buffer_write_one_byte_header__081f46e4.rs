//! S865 stock function at 0x081f46e4 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/get_buffer_write_one_byte_header__081f46e4.c`
//! (entry under its Task IS name). Written to the Task
//! IX idiom standard v2: a scoped volatile helper for
//! the header store, each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — obtains a buffer from the
//! first callee, writes the one-byte header at its head
//! when the buffer is non-null, hands the buffer to the
//! second callee, and when both results are non-null
//! runs the third callee with the buffer as both
//! leading arguments; returns the second callee's
//! result.

#![no_std]

extern "C" {
    fn ext_081ed0f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ed10c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f45ac(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile byte write (the header byte at the
/// buffer head).
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn get_buffer_write_one_byte_header__081f46e4(header_byte: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let u = unsafe { ext_081ed0f0(1, a1, a2, a3) };
    if u != 0 {
        unsafe { write_byte(u, header_byte as u8) };
    }
    let v = unsafe { ext_081f45ac(0x14, u, a2, a3) };
    if v != 0 && u != 0 {
        unsafe { ext_081ed10c(u, u, a2, a3) };
    }
    v
}
