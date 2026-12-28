//! S865 stock function at 0x081f061c — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081f061c.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the global pointer is sampled before the first
//! callee runs; a null global or a null first argument
//! yields 0x0B, a failing second callee yields 0x09, a
//! first-callee result of 1 is stored as a byte into
//! the global record at +15 and yields 0, a result of 3
//! yields 0 and anything else yields 1), but what the
//! callees validate is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081effd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f0514(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed slot holding the global record pointer.
const GLOBAL_SLOT: u32 = 0x14230E48;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_081f061c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let g = unsafe { read_word(GLOBAL_SLOT) };
    let ret = unsafe { ext_081effd4(a0, a1, a2, GLOBAL_SLOT) };
    if g == 0 || a0 == 0 {
        return 0x0B;
    }
    if (unsafe { ext_081f0514(0, a1, a2, GLOBAL_SLOT) }) == 0 {
        return 0x09;
    }
    if ret == 1 {
        unsafe { write_byte(g.wrapping_add(15), ret as u8) };
        return 0;
    }
    if ret == 3 {
        0
    } else {
        1
    }
}
