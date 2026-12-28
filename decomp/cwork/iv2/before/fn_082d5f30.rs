//! S865 stock function at 0x082d5f30 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082d5f30.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08308f30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083091d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309320(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309970(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d5f30(_a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    // The chain head is reloaded after the first callee,
    // as in the C.
    unsafe {
        let base = core::ptr::read_volatile((0x0402445C + 32) as *const u32);
        let n1 = core::ptr::read_volatile(base.wrapping_add(28) as *const u32);
        let n2 = core::ptr::read_volatile(n1.wrapping_add(4) as *const u32);
        let v = core::ptr::read_volatile(n2.wrapping_add(4) as *const u32);
        if v != 0 {
            let w = core::ptr::read_volatile(n1.wrapping_add(252) as *const u32);
            if w != v {
                ext_08309150(v, a1, n2, w);
                let m1 = core::ptr::read_volatile(base.wrapping_add(28) as *const u32);
                let m2 = core::ptr::read_volatile(m1.wrapping_add(4) as *const u32);
                core::ptr::write_volatile(m2.wrapping_add(4) as *mut u32, 0);
            }
        }
        let hw = core::ptr::read_volatile((0xB0010000u32 + 1544) as *const u16) as u32;
        let mut c1 = a1;
        let mut c2 = n2;
        if (0x6004 & hw) == 0 {
            ext_08309970(base, a1, n2, hw);
        } else {
            c2 = 0x6004;
            let q = core::ptr::read_volatile(base.wrapping_add(28) as *const u32);
            let r = ext_08309320(q, a1, 0x6004, hw);
            if r != 0 {
                let q2 = core::ptr::read_volatile(base.wrapping_add(28) as *const u32);
                ext_08308f30(q2, 0, 0x6004, hw);
                c1 = 0;
            }
        }
        ext_083091d0(base, c1, c2, hw);
        base
    }
}
