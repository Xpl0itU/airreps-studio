//! S865 stock function at 0x08365380 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_08365380.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (two length-prefixed buffers are chained: a flag bit is
//! set in the globals word at 0x04025B98 + 696, the word
//! at the second buffer's head + 1 — an unaligned read,
//! transcribed as the C renders it — is doubled into the
//! second buffer at +8 and a dispatch callee runs over
//! both; when the signed byte at +340 is negative the
//! doubled word is published at +656 and the dispatch
//! repeats against a fixed target), but what the buffers
//! carry is not established, so the entry keeps its fn_
//! name.

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base.
const BASE: u32 = 0x04025B98;

#[no_mangle]
pub extern "C" fn fn_08365380(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the globals
    // block and the caller buffers: the unsafe boundary.
    unsafe {
        let h = core::ptr::read_volatile(a0 as *const u16) as u32;
        let w = core::ptr::read_volatile(BASE.wrapping_add(696) as *const u32);
        let p = core::ptr::read_volatile(BASE.wrapping_add(740) as *const u32);
        core::ptr::write_volatile(BASE.wrapping_add(696) as *mut u32, w | 0x00800000);
        let h2 = core::ptr::read_volatile(p as *const u16) as u32;
        let q = a0.wrapping_add(h);
        let pb = p.wrapping_add(h2);
        let shifted = core::ptr::read_volatile(q.wrapping_add(1) as *const u32) << 1;
        core::ptr::write_volatile(pb.wrapping_add(8) as *mut u32, shifted);
        let arg1v = q.wrapping_add(6);
        let ret = ext_08342ba0(pb.wrapping_add(0xC), arg1v, 0xA, shifted);
        let s = core::ptr::read_volatile(BASE.wrapping_add(340) as *const i8) as i32;
        if s >= 0 {
            return ret;
        }
        let w2 = core::ptr::read_volatile(pb.wrapping_add(8) as *const u32);
        core::ptr::write_volatile(BASE.wrapping_add(656) as *mut u32, w2);
        ext_08342ba0(BASE.wrapping_add(0x284), arg1v, 0xA, w2)
    }
}
