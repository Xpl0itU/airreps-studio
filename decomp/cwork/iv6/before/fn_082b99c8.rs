//! S865 stock function at 0x082b99c8 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082b/app_fn_082b99c8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (assembles a 5-byte record at a0 + (halfword at a0):
//! a marker byte 0x24, a clamped signed difference byte, a
//! flags byte whose low two bits are equality tests of
//! signed bytes from the a1-relative block against a
//! reference byte, a copied signed byte, and a byte
//! averaging a signed byte with a tenth of a global
//! halfword), but what the record encodes is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b99c8(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the caller
    // objects and the fixed globals: the unsafe boundary
    // (caller buffers and fixed addresses).
    unsafe {
        let sb = |p: u32| core::ptr::read_volatile(p as *const i8) as i32;
        let ub = |p: u32| core::ptr::read_volatile(p as *const u8) as u32;
        ext_082cf634(ub(a1.wrapping_add(4)), 0, 5, a0);
        let base7 = a1.wrapping_add(ub(a1.wrapping_add(135)));
        let h = core::ptr::read_volatile(a0 as *const u16) as u32;
        let s8 = sb(base7.wrapping_add(120));
        core::ptr::write_volatile(a0.wrapping_add(h) as *mut u8, 0x24);
        let out = a0.wrapping_add(h);
        let t = ext_082d2fec(0x18, a1.wrapping_add(0x1D4), 0x24, h);
        let byte4 = if t != 0 {
            0xFF
        } else {
            let c122 = sb(0x14242404u32.wrapping_add(122));
            let b428 = ub(a1.wrapping_add(428));
            let sub = sb(base7.wrapping_add(130));
            let adj = if b428 != 0 { !0x27i32 } else { c122 };
            let diff = sub.wrapping_sub(adj);
            if diff <= 0 {
                0
            } else {
                diff as u32
            }
        };
        core::ptr::write_volatile(out.wrapping_add(4) as *mut u8, byte4 as u8);
        let cur = ub(out.wrapping_add(4));
        ext_081fd344(0, 0x060C707B, 1, cur);
        let d1 = sb(base7.wrapping_add(124)).wrapping_sub(s8);
        let bit0 = if d1 == 0 { 1 } else { 0 };
        let b1 = ub(out.wrapping_add(1));
        core::ptr::write_volatile(
            out.wrapping_add(1) as *mut u8,
            ((b1 & !1) | (bit0 & 1)) as u8,
        );
        let d2 = sb(base7.wrapping_add(122)).wrapping_sub(s8);
        let bit1 = if d2 == 0 { 1 } else { 0 };
        let b1b = ub(out.wrapping_add(1));
        core::ptr::write_volatile(
            out.wrapping_add(1) as *mut u8,
            ((b1b & 1) | (bit1 << 1)) as u8,
        );
        core::ptr::write_volatile(
            out.wrapping_add(2) as *mut u8,
            sb(a1.wrapping_add(133)) as u8,
        );
        let avg = (core::ptr::read_volatile(0x142422A4u32.wrapping_add(130) as *const i16) as i32) / 10;
        core::ptr::write_volatile(out.wrapping_add(3) as *mut u8, s8.wrapping_add(avg) as u8);
        a0
    }
}
