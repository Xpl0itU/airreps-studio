//! S865 stock function at 0x08267e78 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0826/app_fn_08267e78.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (dispatches on the state word at 0x14240558: state 1
//! performs three discarded volatile reads of the
//! neighbouring words, in the C's order, and returns the
//! constant 0x0832A20D; states 2 and 3 forward the words
//! at +16 and +4 to the callee; any other state returns
//! a0 unchanged), but what the states select is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267818(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// State block base.
const STATE: u32 = 0x14240558;

#[no_mangle]
pub extern "C" fn fn_08267e78(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile reads of the state block,
    // including the discarded reads (they are observable):
    // the unsafe boundary (fixed address).
    unsafe {
        let w0 = core::ptr::read_volatile(STATE as *const u32);
        if w0 == 1 {
            let _ = core::ptr::read_volatile(STATE.wrapping_add(8) as *const u32);
            let _ = core::ptr::read_volatile(STATE.wrapping_add(12) as *const u32);
            let _ = core::ptr::read_volatile(STATE.wrapping_add(4) as *const u32);
            return 0x0832A20D;
        }
        if w0 != 2 && w0 != 3 {
            return a0;
        }
        let _ = core::ptr::read_volatile(STATE.wrapping_add(12) as *const u32);
        let _ = core::ptr::read_volatile(STATE.wrapping_add(8) as *const u32);
        let v4 = core::ptr::read_volatile(STATE.wrapping_add(4) as *const u32);
        let v16 = core::ptr::read_volatile(STATE.wrapping_add(16) as *const u32);
        ext_08267818(0, v16, 3, v4)
    }
}
