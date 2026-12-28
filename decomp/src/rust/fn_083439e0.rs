//! S865 stock function at 0x083439e0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_083439e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a setup callee fills a local cell, the
//! control register at peripheral + 1028 is sequenced
//! through bit clear/set steps, data registers are
//! programmed from the arguments, two callees run,
//! and the body spins on the control register's 0x80
//! bit before returning the result register at
//! +1036), but the peripheral program's purpose is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08342dd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08342e1c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083431e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Peripheral register block base.
const BASE: u32 = 0xA2020000;
/// Control register offset.
const CTRL: usize = 1028;
/// Field mask for the data register at +1024.
const FIELD: u32 = 0x001FFFFF;

#[inline(always)]
fn reg(off: usize) -> *mut u32 {
    (BASE as *mut u8).wrapping_add(off) as *mut u32
}

#[no_mangle]
pub extern "C" fn fn_083439e0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The cell is a plain local; only its address
    // crosses the FFI boundary (the setup callee
    // writes it, the second callee receives its value).
    let mut cell: u32 = 0;
    // FFI calls and volatile accesses to the
    // peripheral registers: the unsafe boundary
    // (memory-mapped registers are genuinely raw).
    unsafe {
        ext_08342dd8(&mut cell as *mut u32 as u32, a1, a2, a3);
        let ctrl = reg(CTRL);
        let w = core::ptr::read_volatile(ctrl);
        core::ptr::write_volatile(ctrl, w & !0x00010000);
        let w = core::ptr::read_volatile(ctrl) | 0x01000000;
        core::ptr::write_volatile(ctrl, w);
        let w = core::ptr::read_volatile(ctrl);
        core::ptr::write_volatile(ctrl, w & !0x01000000);
        core::ptr::write_volatile(reg(548), a1 + (a0 << 8));
        let data = reg(1024);
        let w = core::ptr::read_volatile(data);
        core::ptr::write_volatile(data, (w & !FIELD) | (a2 & FIELD));
        let w = core::ptr::read_volatile(ctrl) | 0x00010000;
        core::ptr::write_volatile(ctrl, w);
        let r3v = w;
        ext_08342e1c(cell, a1, a2, r3v);
        let arg = if a0 == 1 || (a0.wrapping_sub(4) <= 2) { 0x64 } else { 5 };
        ext_083431e4(arg, a1, a2, r3v);
        while (core::ptr::read_volatile(ctrl) & 0x80) != 0 {}
        core::ptr::read_volatile(reg(1036))
    }
}
