//! S865 stock function at 0x082a8278 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a8278.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a probe callee returning 0xFF short-circuits to 0;
//! otherwise a global counter byte at 0x14242404 + 2041
//! is decremented, two notification callees run with the
//! probe result, a word at 0xB0010000 + 752 is read and
//! discarded — the read is observable and kept — and 1
//! is returned), but what the counter meters is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082989c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309070(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global counter byte.
const CELL: u32 = 0x14242404 + 2041;

#[no_mangle]
pub extern "C" fn fn_082a8278(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the counter and
    // the discarded-read cell: the unsafe boundary (fixed
    // addresses).
    unsafe {
        let v = ext_08309070(a0, a1, a2, a3);
        if v == 0xFF {
            return 0;
        }
        let b = core::ptr::read_volatile(CELL as *const u8) as u32;
        core::ptr::write_volatile(CELL as *mut u8, b.wrapping_sub(1) as u8);
        ext_081fd344(0, 0x0605BBA3, 1, v);
        ext_082989c0(v, 0x0605BBA3, 1, v);
        let _ = core::ptr::read_volatile((0xB0010000u32 + 752) as *const u32);
        1
    }
}
