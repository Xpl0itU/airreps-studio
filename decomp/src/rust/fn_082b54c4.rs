//! S865 stock function at 0x082b54c4 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/082b/app_fn_082b54c4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a sibling of append_byte_fill_tail_fields__0829bda2
//! over the same globals block: a callee pass over the
//! length-prefixed buffer at a1, the marker byte 0x14 at
//! its current end, then four halfwords copied from the
//! record reached through the globals word at
//! 0x14242404 + 296 — the source pointer reloaded before
//! each copy, exactly as the C renders it), but what the
//! record carries is not established, so the entry keeps
//! its fn_ name. Returns a1.

#![no_std]

extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base.
const G: u32 = 0x14242404;

#[no_mangle]
pub extern "C" fn fn_082b54c4(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses to the globals
    // block and the caller buffer: the unsafe boundary.
    unsafe {
        let g = core::ptr::read_volatile(G as *const u32);
        ext_082cf634(a0, 0, 9, a1);
        let n = core::ptr::read_volatile(a1 as *const u16) as u32;
        core::ptr::write_volatile(a1.wrapping_add(n) as *mut u8, 0x14);
        let dst = a1.wrapping_add(n);
        for k in 0..4u32 {
            let src = core::ptr::read_volatile(g.wrapping_add(296) as *const u32);
            let v = core::ptr::read_volatile(src.wrapping_add(2 + 2 * k) as *const u16);
            core::ptr::write_volatile(dst.wrapping_add(1 + 2 * k) as *mut u16, v);
        }
        a1
    }
}
