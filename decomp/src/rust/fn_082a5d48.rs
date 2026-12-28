//! S865 stock function at 0x082a5d48 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a5d48.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the gate is the low bit of the halfword at a0 + [a0] +
//! 3: two argument-shaping paths — a globals-publishing
//! path when a derived halfword pair is in range and
//! ordered, a fallback that patches a byte in the first
//! callee's result — leave different values in the last
//! two calls' argument registers), but what is being
//! validated or dispatched is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a5d48(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the caller
    // buffer and the globals pair: the unsafe boundary.
    unsafe {
        let h0 = core::ptr::read_volatile(a0 as *const u16) as u32;
        let v = ext_082abdb2(0x0C1E, 1, a2, a3);
        if v == 0 {
            return 1;
        }
        let p = a0.wrapping_add(h0);
        let h3 = core::ptr::read_volatile(p.wrapping_add(3) as *const u16) as u32;
        let mut x1 = h3 << 31;
        let mut x2;
        let mut x3;
        let mut alt = false;
        let mut h5 = 0u32;
        if (h3 & 1) == 0 {
            let t = h3.wrapping_sub(0x12) & 0xFFFF;
            x1 = t;
            if t <= 0xFEE {
                h5 = core::ptr::read_volatile(p.wrapping_add(5) as *const u16) as u32;
                x1 = h5;
                if h5 > 0x10 && h3 >= h5 {
                    alt = true;
                }
            }
        }
        if alt {
            core::ptr::write_volatile(0x142422A4u32.wrapping_add(2) as *mut u16, h3 as u16);
            core::ptr::write_volatile(0x142422A4u32.wrapping_add(4) as *mut u16, h5 as u16);
            x2 = h3;
            x3 = h5;
        } else {
            let q = (core::ptr::read_volatile(v as *const u16) as u32).wrapping_add(v);
            core::ptr::write_volatile(q.wrapping_add(5) as *mut u8, 0x12);
            x2 = 0x12;
            x3 = q;
        }
        ext_08309150(a0, x1, x2, x3);
        ext_082abc2c(v, x1, x2, x3);
        0
    }
}
