//! S865 stock function at 0x08361c0c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_08361c0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (builds a record at the buffer reached through the
//! globals word at 0x04025B98 + 236: length halfword 0xC
//! at its head, marker bytes at +9/+10, a byte from a0 at
//! +12, the globals word at +232 stored at +20, and six
//! tail bytes copied in order from the record reached
//! through a0 + 12), but what the record represents is
//! not established, so the entry keeps its fn_ name.
//! Returns the buffer base. No callee is involved.

#![no_std]

/// Globals block base.
const G: u32 = 0x04025B98;

#[no_mangle]
pub extern "C" fn fn_08361c0c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses to the globals block and the
    // caller records: the unsafe boundary (fixed address,
    // caller buffers).
    unsafe {
        let ub = |p: u32| core::ptr::read_volatile(p as *const u8) as u32;
        let wd = |p: u32| core::ptr::read_volatile(p as *const u32);
        let sb = |p: u32, v: u32| core::ptr::write_volatile(p as *mut u8, v as u8);
        let base = wd(G.wrapping_add(236));
        let dst = base.wrapping_add(12);
        core::ptr::write_volatile(base as *mut u16, 0xC);
        sb(dst.wrapping_sub(3), 0xFF);
        sb(dst.wrapping_sub(2), 0);
        let src = wd(a0.wrapping_add(12));
        sb(dst, 0);
        sb(dst.wrapping_add(1), ub(a0));
        core::ptr::write_volatile(dst.wrapping_add(8) as *mut u32, wd(G.wrapping_add(232)));
        for k in 0..6u32 {
            sb(dst.wrapping_add(2 + k), ub(src.wrapping_add(6 + k)));
        }
        base
    }
}
