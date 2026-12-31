//! S865 stock function at 0x0835be7c — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! the superseded C rewrite (see git history). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body initialises the block at the
//! fixed address 0x04025B98 (two bytes cleared, a word
//! and a halfword copied in from the block at
//! 0xB0010000) and returns 0x04025B98 + 0x1AD, a pointer
//! into the block. No argument is used.

#![no_std]

extern "C" {
    fn ext_08366578(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn init_fixed_struct(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let b: u32 = 0x04025B98;
    let c: u32 = 0xB0010000;
    // Volatile accesses at the two fixed addresses: the
    // unsafe boundary, mirroring the C's widths and order.
    let h = unsafe {
        core::ptr::write_volatile(b.wrapping_add(428) as *mut u8, 0);
        core::ptr::write_volatile(b.wrapping_add(469) as *mut u8, 0);
        let w = core::ptr::read_volatile(c.wrapping_add(260) as *const u32);
        core::ptr::write_volatile(b.wrapping_add(528) as *mut u32, w);
        let h = core::ptr::read_volatile(c.wrapping_add(264) as *const u16);
        core::ptr::write_volatile(b.wrapping_add(532) as *mut u16, h);
        core::ptr::write_volatile(b.wrapping_add(524) as *mut u8, 0);
        h
    };
    // OC fix (NX R3 F17): stock tail-calls thunk
    // 0x08366578 with (b + 0x1AD, 0, 0x28, the halfword
    // from c + 264); its result is the return.
    unsafe { ext_08366578(b.wrapping_add(0x1AD), 0, 0x28, h as u32) }
}
