//! S865 stock function at 0x0822ba44 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0822/app_fn_0822ba44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081ecc76(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b478(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b99c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0822ba44(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the two volatile byte reads at the
    // fixed block: the unsafe boundary, mirroring the C.
    unsafe {
        // The C computes `saved` on both arms and discards
        // it; the call on the a2 == 0 arm is observable and
        // stays.
        let _saved = if a2 != 0 {
            2
        } else {
            ext_081ecc76(a0, a1, a2, a3)
        };
        let tag: u32;
        if ext_0822b478(a0, a1, a2, a3) != 0 {
            ext_0822b99c(a0, a1, a2, a3);
            tag = a0;
        } else {
            let b16 = core::ptr::read_volatile((0x142353B4 + 16) as *const u8) as u32;
            if b16 == 0 {
                tag = 0x7F;
            } else {
                let b4 = core::ptr::read_volatile((0x142353B4 + 4) as *const u8) as u32;
                tag = b4 | 0x80;
                ext_0822b99c(b4, a1, b16, 0x142353B4);
            }
        }
        ext_08309260(0x08339024, 0x06091672, 2, tag);
    }
    a0
}
