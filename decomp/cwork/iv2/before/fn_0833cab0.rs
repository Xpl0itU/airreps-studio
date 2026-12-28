//! S865 stock function at 0x0833cab0 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833cab0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0833ba48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833c460(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833c7e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083401c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833cab0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the fixed-address volatile accesses:
    // the unsafe boundary, mirroring the C's access mix.
    unsafe {
        let mut slot1 = a1;
        let mut slot2 = a2;
        let mut slot3 = a3;
        let mut r = a0;
        if a0 != 0 {
            let w = core::ptr::read_volatile(0x1420B254 as *const u32);
            if w != 0 {
                r = ext_083401c0(0x060148D7 + 0x3A, 0x060148D7, 0x517, w);
                slot1 = 0x060148D7;
                slot2 = 0x517;
                slot3 = w;
            }
            r = ext_0833c7e8(r, slot1, slot2, slot3);
            r = ext_0833c460(a0, 0, slot2, slot3);
            r = ext_0833ba48(r, 0, slot2, slot3);
            if r != 0 {
                return r;
            }
        }
        core::ptr::write_volatile(0xE000ED04 as *mut u32, 0x10000000);
        0
    }
}
