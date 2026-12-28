//! S865 stock function at 0x0825e8fc — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_0825e8fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0825b088(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825e8fc(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        if a0 == 0 {
            return ext_08309260(0x08339008, 0x060BA07F, 0, a3);
        }
        let mut b = core::ptr::read_volatile(a0 as *const u8) as u32;
        let t = ext_08309260(0x08339008, 0x060BA0CF, 1, b);
        b = core::ptr::read_volatile(a0 as *const u8) as u32;
        let mut base = core::ptr::read_volatile(0x1423B38C as *const u32);
        core::ptr::write_volatile(base.wrapping_add(50) as *mut u8, b as u8);
        ext_0825b088(t, 0x060BA0CF, b, base);
        base = core::ptr::read_volatile(0x1423B38C as *const u32);
        core::ptr::read_volatile(base.wrapping_add(15) as *const u8) as u32
    }
}
