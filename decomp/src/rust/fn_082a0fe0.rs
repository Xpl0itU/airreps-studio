//! S865 stock function at 0x082a0fe0 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a0fe0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a validation cascade over the length-prefixed buffer
//! at a0 and the object returned by the probe callee:
//! each failed check exits through the same tail callee
//! with a distinct third argument — 0x24 for the two early
//! checks, 0x1E when the object's byte at +5 matches the
//! buffer's low bit — and a final dispatch when all checks
//! pass), but what is validated is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082a0c7a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a0fe0(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile reads of the caller buffer
    // and the probed object: the unsafe boundary.
    unsafe {
        let h = core::ptr::read_volatile(a0 as *const u16) as u32;
        let p = a0.wrapping_add(h);
        let b = core::ptr::read_volatile(p.wrapping_sub(3) as *const u8) as u32;
        let v = ext_082d0ab0(b, a1, a2, p);
        let w = ext_082d2fdc(0x13, v.wrapping_add(0x2B0), a2, p);
        if w != 0 {
            ext_082a0c7a(a0, 0x13, 0x24, p);
            return 0;
        }
        let flag = core::ptr::read_volatile(v.wrapping_add(658) as *const u8) as u32;
        if flag != 0 {
            ext_082a0c7a(a0, 0x13, 0x24, flag);
            return 0;
        }
        let h2 = core::ptr::read_volatile(a0 as *const u16) as u32;
        let bb = core::ptr::read_volatile(v.wrapping_add(5) as *const u8) as u32;
        let t = (core::ptr::read_volatile(h2.wrapping_add(a0) as *const u8) as u32) & 1;
        if bb == t {
            ext_082a0c7a(a0, 0x13, 0x1E, t);
            return 0;
        }
        ext_082d0d90(v, 9, a0, t);
        0
    }
}
