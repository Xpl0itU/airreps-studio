//! S865 stock function at 0x0827902c — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0827/app_fn_0827902c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (gated on the byte at a0 + 118: fields of the object at
//! a0 are scattered into the record at the cursor word in
//! a1 + 12 — a head halfword, two bytes, a byte at +32 and
//! overlapping halfwords at +33/+35 — five fixed segment
//! copies through the same callee follow, and the cursor
//! is advanced by 0x2D), but what the record assembles is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0827902c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the caller
    // objects: the unsafe boundary.
    unsafe {
        if core::ptr::read_volatile(a0.wrapping_add(118) as *const u8) == 0 {
            return 0;
        }
        let dst = core::ptr::read_volatile(a1.wrapping_add(12) as *const u32);
        let b40 = core::ptr::read_volatile(a0.wrapping_add(40) as *const u8) as u32;
        ext_081fc2e4(0x0830F803, 0x060463A0, 6, b40);
        core::ptr::write_volatile(
            dst as *mut u16,
            core::ptr::read_volatile(a0.wrapping_add(4) as *const u16),
        );
        core::ptr::write_volatile(
            dst.wrapping_add(2) as *mut u8,
            core::ptr::read_volatile(a0.wrapping_add(24) as *const u8),
        );
        core::ptr::write_volatile(
            dst.wrapping_add(3) as *mut u8,
            core::ptr::read_volatile(a0.wrapping_add(25) as *const u8),
        );
        core::ptr::write_volatile(
            dst.wrapping_add(32) as *mut u8,
            core::ptr::read_volatile(a0.wrapping_add(55) as *const u8),
        );
        core::ptr::write_volatile(
            dst.wrapping_add(33) as *mut u16,
            core::ptr::read_volatile(a0.wrapping_add(61) as *const u16),
        );
        let w63 = core::ptr::read_volatile(a0.wrapping_add(63) as *const u16) as u32;
        core::ptr::write_volatile(dst.wrapping_add(35) as *mut u16, w63 as u16);
        ext_08283798(dst.wrapping_add(0x25), a0.wrapping_add(0x6C), 8, w63);
        ext_08283798(dst.wrapping_add(4), a0.wrapping_add(0x1B), 7, w63);
        ext_08283798(dst.wrapping_add(0x0B), a0.wrapping_add(0x22), 7, w63);
        ext_08283798(dst.wrapping_add(0x12), a0.wrapping_add(0x29), 7, w63);
        ext_08283798(dst.wrapping_add(0x19), a0.wrapping_add(0x30), 7, w63);
        let w = core::ptr::read_volatile(a1.wrapping_add(12) as *const u32);
        core::ptr::write_volatile(
            a1.wrapping_add(12) as *mut u32,
            w.wrapping_add(0x2D),
        );
        0
    }
}
