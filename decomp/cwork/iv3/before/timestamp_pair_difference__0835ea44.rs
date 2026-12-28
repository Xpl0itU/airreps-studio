//! S865 stock function at 0x0835ea44 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/timestamp_pair_difference__0835ea44.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — computes the
//! difference of two timestamp-like pairs (a masked
//! word and a halfword at +4): the halfword delta is
//! normalised into a 0x9C4 modulus, its quotient folds
//! into the word delta, and the resulting pair is
//! written to the output argument. Returns the word
//! mask 0x0FFFFFFC.

#![no_std]

#[no_mangle]
pub extern "C" fn timestamp_pair_difference__0835ea44(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the two input pairs and
    // the output pair: the unsafe boundary (caller
    // buffers of unprovable extent). The arithmetic
    // between the accesses is plain safe code.
    unsafe {
        let x = a0 as *const u8;
        let y = a1 as *const u8;
        let dh = (core::ptr::read_volatile(x.add(4) as *const u16) as u32)
            .wrapping_sub(core::ptr::read_volatile(y.add(4) as *const u16) as u32);
        let w0 = core::ptr::read_volatile(x as *const u32) & 0x0FFFFFFC;
        let w1 = core::ptr::read_volatile(y as *const u32) & 0x0FFFFFFC;
        let dw = w0.wrapping_sub(w1);
        let t = dh.wrapping_add(0x9C4) & 0xFFFF;
        let v = dw.wrapping_sub(4).wrapping_add(t / 0x271);
        let out = a2 as *mut u8;
        core::ptr::write_volatile(out as *mut u32, v & !0xF0000000);
        core::ptr::write_volatile(out.add(4) as *mut u16, (t % 0x9C4) as u16);
        0x0FFFFFFC
    }
}
