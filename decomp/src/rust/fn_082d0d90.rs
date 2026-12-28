//! S865 stock function at 0x082d0d90 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d0d90.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the dispatch callee behind fn_0829fe1c's validation: a
//! zero a0 raises a callee first and execution continues
//! into the reads at a0, exactly as the C renders it; a
//! global counter at 0x14242FCC is incremented and stamped
//! with a1 into the tail of the length-prefixed buffer at
//! a2, then the byte at a0 selects the handler offsets
//! +0x324/+0x334, +0x19C, +0x190 or a log call), but what
//! the message types mean is not established, so the
//! entry keeps its fn_ name. Returns a0.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cc082(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083090a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global counter cell.
const CNT: u32 = 0x14242FCC;

#[no_mangle]
pub extern "C" fn fn_082d0d90(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the counter,
    // the buffer and the object: the unsafe boundary.
    unsafe {
        if a0 == 0 {
            ext_08309150(a2, a1, a2, a3);
        }
        let cnt = core::ptr::read_volatile(CNT as *const u16) as u32;
        core::ptr::write_volatile(CNT as *mut u16, cnt.wrapping_add(1) as u16);
        let p = a2.wrapping_add(core::ptr::read_volatile(a2 as *const u16) as u32);
        core::ptr::write_volatile(p.wrapping_sub(7) as *mut u8, a1 as u8);
        core::ptr::write_volatile(p.wrapping_sub(6) as *mut u16, cnt as u16);
        let b = core::ptr::read_volatile(a0 as *const u8) as u32;
        if b == 0 {
            let b5 = core::ptr::read_volatile(a0.wrapping_add(5) as *const u8) as u32;
            if b5 == 0 {
                ext_082cc082(a2, a0.wrapping_add(0x324), cnt, b5);
            }
            ext_083090a0(a0.wrapping_add(0x334), a2, cnt, b5);
            return a0;
        }
        if b == 1 {
            let q = a2.wrapping_add(core::ptr::read_volatile(a2 as *const u16) as u32);
            let b8 = core::ptr::read_volatile(q.wrapping_sub(8) as *const u8) as u32;
            if b8 == 6 {
                let b2 = core::ptr::read_volatile(q.wrapping_sub(2) as *const u8) as u32;
                if b2 != 0 {
                    ext_08267dd4(0x0832E881, 0x083306B4, 0x779, b2);
                }
                ext_083090a0(a0.wrapping_add(0x19C), a2, cnt, b2);
                return a0;
            }
            ext_083090a0(a0.wrapping_add(0x190), a2, cnt, b8);
            return a0;
        }
        ext_08267dd4(0x0832E881, 0x083306B4, 0x781, b);
        a0
    }
}
