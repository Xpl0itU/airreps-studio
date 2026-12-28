//! S865 stock function at 0x08245aa4 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0824/app_fn_08245aa4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a fixed register-programming script over the block at
//! 0x1423A6B0, sibling of fn_08245a30: the byte pair stored
//! at +162/+163 is 0x50/6 only when the gate byte at
//! 0x1423A680 + 8 is nonzero and the gate word equals
//! 0xA, and 0x40/9 otherwise; constant halfwords and bytes
//! are interleaved with three callee passes), but what the
//! block configures is not established, so the entry keeps
//! its fn_ name. No argument is used.

#![no_std]

extern "C" {
    fn ext_0824554c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08245604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082458c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Gate block base.
const GATE: u32 = 0x1423A680;
/// Programmed block base.
const BLOCK: u32 = 0x1423A6B0;

#[no_mangle]
pub extern "C" fn fn_08245aa4(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the fixed
    // blocks: the unsafe boundary (fixed addresses).
    unsafe {
        let mut x = 0x40u32;
        let mut y = 9u32;
        let b8 = core::ptr::read_volatile(GATE.wrapping_add(8) as *const u8) as u32;
        if b8 != 0 {
            let w = core::ptr::read_volatile(GATE as *const u32);
            if w == 0xA {
                x = 0x50;
                y = 6;
            }
        }
        core::ptr::write_volatile(BLOCK.wrapping_add(162) as *mut u8, x as u8);
        core::ptr::write_volatile(BLOCK.wrapping_add(163) as *mut u8, y as u8);
        core::ptr::write_volatile(BLOCK.wrapping_add(158) as *mut u16, 1);
        core::ptr::write_volatile(BLOCK.wrapping_add(160) as *mut u8, 1);
        ext_08245604(BLOCK, 2, 0, 1);
        core::ptr::write_volatile(BLOCK.wrapping_add(950) as *mut u16, 0x102);
        core::ptr::write_volatile(BLOCK.wrapping_add(954) as *mut u16, 0x0D3F);
        core::ptr::write_volatile(BLOCK.wrapping_add(952) as *mut u8, 1);
        ext_082458c8(BLOCK, 2, 0, 0x0D3F);
        core::ptr::write_volatile(BLOCK.wrapping_add(10) as *mut u16, 0x101);
        core::ptr::write_volatile(BLOCK.wrapping_add(12) as *mut u16, 0x101);
        let b20 = core::ptr::read_volatile(GATE.wrapping_add(20) as *const u8) as u32;
        ext_0824554c(BLOCK, b20, 0, 0x101);
        0
    }
}
