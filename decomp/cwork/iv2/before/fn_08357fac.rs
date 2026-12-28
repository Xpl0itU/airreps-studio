//! S865 stock function at 0x08357fac — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/0835/app_fn_08357fac.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0835e6c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08357fac(params: u32, factor: u32, state: u32, _a3: u32) -> u32 {
    // Volatile accesses through the two caller objects,
    // plus the ext_ calls: the unsafe boundary, mirroring
    // the C's access mix. The word read at params + 1 is
    // unaligned in the C and uses the unaligned helper, as
    // in the Task IR ports. The C computes r5v on both
    // arms and discards it; its volatile reads are
    // observable and stay.
    unsafe {
        let w128 = core::ptr::read_volatile(state.wrapping_add(128) as *const u32);
        let pp = core::ptr::read_volatile(state.wrapping_add(16) as *const u32);
        let prod = w128.wrapping_mul(factor);
        let _r5v: u32 = if factor == 0 {
            factor
        } else {
            let h8 = core::ptr::read_volatile(params.wrapping_add(8) as *const u16) as u32;
            let h6 = core::ptr::read_volatile(params.wrapping_add(6) as *const u16) as u32;
            let t = h8.wrapping_sub(1).wrapping_sub(h6).wrapping_add(prod);
            (if h8 != 0 { t / h8 } else { 0 }) & 0xFFFF
        };
        let w56 = core::ptr::read_volatile(state.wrapping_add(56) as *const u32);
        core::ptr::write_volatile(
            state.wrapping_add(56) as *mut u32,
            w56.wrapping_sub(prod << 2) & !0xF0000000,
        );
        let h10 = core::ptr::read_volatile(pp.wrapping_add(10) as *const u16) as u32;
        let d = h10.wrapping_sub(factor);
        core::ptr::write_volatile(pp.wrapping_add(10) as *mut u16, d as u16);
        let b7 = core::ptr::read_volatile(pp.wrapping_add(7) as *const u8) as u32;
        if b7 & 1 != 0 {
            let h6b = core::ptr::read_volatile(params.wrapping_add(6) as *const u16) as u32;
            let w56b = core::ptr::read_volatile(state.wrapping_add(56) as *const u32);
            core::ptr::write_volatile(
                state.wrapping_add(56) as *mut u32,
                w56b.wrapping_add(h6b << 2) & !0xF0000000,
            );
        } else {
            let w1 = core::ptr::read_unaligned(params.wrapping_add(1) as *const u32);
            ext_0835e6c4(w1, state.wrapping_add(0x38), state.wrapping_add(0x38), b7);
        }
        let b0 = core::ptr::read_volatile(state as *const u8) as u32;
        ext_08366168(1, 0x060CD8A2, 1, b0);
        let h8b = core::ptr::read_volatile(params.wrapping_add(8) as *const u16) as u32;
        core::ptr::write_volatile(state.wrapping_add(128) as *mut u32, h8b);
        state
    }
}
