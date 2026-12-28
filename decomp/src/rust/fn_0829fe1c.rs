//! S865 stock function at 0x0829fe1c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_0829fe1c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a companion validation of the length-prefixed buffer
//! at a0: the probe callee on the tag byte three from the
//! end and the state word at 0x14242DCC + 56 each raise a
//! distinct log call when they come back zero, then the
//! dispatch callee runs with the state word), but what
//! the buffer or the state means is not established, so
//! the entry keeps its fn_ name. Returns 0 on every path.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global state block.
const STATE: u32 = 0x14242DCC;

#[no_mangle]
pub extern "C" fn fn_0829fe1c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile reads of the buffer and the
    // state word: the unsafe boundary (caller buffer,
    // fixed address).
    unsafe {
        let end = (core::ptr::read_volatile(a0 as *const u16) as u32).wrapping_add(a0);
        let u = ext_082d0ab0(
            core::ptr::read_volatile(end.wrapping_sub(3) as *const u8) as u32,
            a1,
            a2,
            end,
        );
        if u == 0 {
            ext_08267dd4(0x0832E881, 0x0832EE9A, 0x0901, end);
        }
        let w = core::ptr::read_volatile(STATE.wrapping_add(56) as *const u32);
        if w == 0 {
            ext_08267dd4(0x0832E881, 0x0832EE9A, 0x0902, w);
        }
        ext_082d0d90(u, 0, a0, w);
        0
    }
}
