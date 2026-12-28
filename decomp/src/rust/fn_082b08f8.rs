//! S865 stock function at 0x082b08f8 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/082b/app_fn_082b08f8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b08f8(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile byte accesses: the unsafe
    // boundary, in the C's exact store order.
    unsafe {
        ext_082cf634(a0, 1, 9, a1);
        let n = core::ptr::read_volatile(a1 as *const u16) as u32;
        let p = a1.wrapping_add(n);
        core::ptr::write_volatile((a1 as *mut u8).add(n as usize), 0x75);
        core::ptr::write_volatile((p as *mut u8).add(2), 0x48);
        core::ptr::write_volatile((p as *mut u8).add(3), 0x44);
        core::ptr::write_volatile((p as *mut u8).add(1), 2);
        core::ptr::write_volatile((p as *mut u8).add(4), 0x54);
        ext_08309de0(p.wrapping_add(5), 0x142423CC, 4, 0x54);
        a1
    }
}
