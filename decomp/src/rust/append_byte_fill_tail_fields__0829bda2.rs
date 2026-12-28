//! S865 stock function at 0x0829bda2 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/append_byte_fill_tail_fields__0829bda2.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — appends to the length-prefixed
//! buffer at a1: a notification call carries the byte at
//! a0 + 4, the marker byte 0x11 is stored at the buffer's
//! current end (halfword length at a1), and the tail
//! fields at end + 4/+8/+10/+12 are filled from a callee
//! result and the halfwords at a0 + 88/+90/+92. Returns
//! a1.

#![no_std]

extern "C" {
    fn ext_0829b5ce(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb550(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn append_byte_fill_tail_fields__0829bda2(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the caller
    // buffers: the unsafe boundary.
    unsafe {
        let b4 = core::ptr::read_volatile(a0.wrapping_add(4) as *const u8) as u32;
        ext_0829b5ce(b4, 1, a1, a3);
        let h = core::ptr::read_volatile(a1 as *const u16) as u32;
        core::ptr::write_volatile(a1.wrapping_add(h) as *mut u8, 0x11);
        let q = a1.wrapping_add(h);
        let v = ext_082bb550(a0, 0, 0x11, h);
        core::ptr::write_volatile(q.wrapping_add(4) as *mut u32, v);
        core::ptr::write_volatile(
            q.wrapping_add(8) as *mut u16,
            core::ptr::read_volatile(a0.wrapping_add(88) as *const u16),
        );
        core::ptr::write_volatile(
            q.wrapping_add(10) as *mut u16,
            core::ptr::read_volatile(a0.wrapping_add(90) as *const u16),
        );
        core::ptr::write_volatile(
            q.wrapping_add(12) as *mut u16,
            core::ptr::read_volatile(a0.wrapping_add(92) as *const u16),
        );
        a1
    }
}
