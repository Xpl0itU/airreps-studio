//! S865 stock function at 0x082de130 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082de130.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082de130(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses: the unsafe boundary. The end
    // pointer is returned, as in the C.
    unsafe {
        let len = core::ptr::read_volatile(a0 as *const u16) as u32;
        let end = a0.wrapping_add(len);
        let dst = core::ptr::read_volatile(end.wrapping_add(4) as *const u32);
        core::ptr::write_volatile(dst as *mut u16, 0x14u16);
        core::ptr::write_volatile(dst.wrapping_add(12) as *mut u8, 2u8);
        core::ptr::write_volatile(
            dst.wrapping_add(14) as *mut u16,
            core::ptr::read_volatile(end.wrapping_add(2) as *const u16),
        );
        core::ptr::write_volatile(
            dst.wrapping_add(13) as *mut u8,
            core::ptr::read_volatile(end.wrapping_add(1) as *const u8),
        );
        const G: u32 = 0x04297350;
        core::ptr::write_volatile(
            G.wrapping_add(8) as *mut u32,
            core::ptr::read_volatile(end.wrapping_add(4) as *const u32),
        );
        let b = core::ptr::read_volatile(G.wrapping_add(13) as *const u8) as u32;
        core::ptr::write_volatile(G.wrapping_add(13) as *mut u8, (b & !7u32) as u8);
        core::ptr::write_volatile(G.wrapping_add(16) as *mut u16, 0u16);
        core::ptr::write_volatile(G.wrapping_add(18) as *mut u8, 0u8);
        core::ptr::write_volatile((0x04025B98 + 94) as *mut u8, 1u8);
        end
    }
}
