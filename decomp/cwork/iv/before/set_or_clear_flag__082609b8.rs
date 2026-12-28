//! S865 stock function at 0x082609b8 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_082609b8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081d6b70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn set_or_clear_flag__082609b8(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const G: u32 = 0x1423B45B;
    // FFI calls and the volatile flag-byte accesses: the
    // unsafe boundary. The flag is reloaded before each
    // use, as the C performs it; the middle callee's
    // result is computed and discarded in the C, so it
    // is discarded here too.
    unsafe {
        let flag = core::ptr::read_volatile(G as *const u8) as u32;
        ext_08309260(0x08339008, 0x060BD4A9, 2, flag);
        let flag2 = core::ptr::read_volatile(G as *const u8) as u32;
        if a0 == 0 {
            if flag2 != 0 {
                core::ptr::write_volatile(G as *mut u8, 0u8);
                ext_081d6b70(2, 0, 2, flag2);
            }
        } else {
            if flag2 == 0 {
                core::ptr::write_volatile(G as *mut u8, 1u8);
                ext_081d6b70(2, 1, 2, flag2);
            }
        }
        let flag3 = core::ptr::read_volatile(G as *const u8) as u32;
        ext_08309260(0x08339008, 0x060BD507, 3, flag3)
    }
}
