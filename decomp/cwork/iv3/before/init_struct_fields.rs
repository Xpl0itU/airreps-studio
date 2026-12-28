//! S865 stock function at 0x081cf78c — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! the superseded C rewrite (see git history). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn init_struct_fields(_a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses through the caller's struct
    // pointer: the unsafe boundary. The pointer at
    // a1 + 176 is reloaded before each byte store, as
    // the C performs it.
    unsafe {
        core::ptr::write_volatile(a1.wrapping_add(188) as *mut u32, 0x01000300);
        core::ptr::write_volatile(a1.wrapping_add(220) as *mut u32, 0x142011D1);
        core::ptr::write_volatile(a1.wrapping_add(224) as *mut u32, 0x142019A9);
        core::ptr::write_volatile(a1.wrapping_add(216) as *mut u32, 0x14201921);
        let mut p = core::ptr::read_volatile(a1.wrapping_add(176) as *const u32);
        let q = core::ptr::read_volatile(a1.wrapping_add(172) as *const u32);
        core::ptr::write_volatile(p.wrapping_add(22) as *mut u8, 0xFFu8);
        p = core::ptr::read_volatile(a1.wrapping_add(176) as *const u32);
        core::ptr::write_volatile(p.wrapping_add(23) as *mut u8, 0x38u8);
        p = core::ptr::read_volatile(a1.wrapping_add(176) as *const u32);
        core::ptr::write_volatile(p.wrapping_add(20) as *mut u8, 0x42u8);
        p = core::ptr::read_volatile(a1.wrapping_add(176) as *const u32);
        core::ptr::write_volatile(p.wrapping_add(21) as *mut u8, 0x48u8);
        core::ptr::write_volatile(q.wrapping_add(6) as *mut u8, 0x38u8);
        0
    }
}
