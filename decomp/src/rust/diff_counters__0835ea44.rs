//! S865 stock function at 0x0835ea44 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_0835ea44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the body reads the counter pair
//! (word, halfword at +4) from each of the first two
//! arguments — the same pair layout its sibling counter
//! functions at 0x08346da8/0x0835e978 use — differences
//! the words (masked to 0x0FFFFFFC) and the halfwords
//! under the 0x9C4 wrap, and writes the recombined
//! difference word and the wrapped remainder halfword
//! to the out record.

#![no_std]

#[no_mangle]
pub extern "C" fn diff_counters__0835ea44(a0: u32, a1: u32, out: u32, _a3: u32) -> u32 {
    // Volatile accesses over the caller-supplied
    // records: the unsafe boundary.
    unsafe {
        let dh = (core::ptr::read_volatile((a0 as *mut u8).add(4) as *const u16) as u32)
            .wrapping_sub(core::ptr::read_volatile((a1 as *mut u8).add(4) as *const u16) as u32);
        let w0 = core::ptr::read_volatile(a0 as *const u32) & 0x0FFFFFFC;
        let w1 = core::ptr::read_volatile(a1 as *const u32) & 0x0FFFFFFC;
        let dw = w0.wrapping_sub(w1);
        let t = dh.wrapping_add(0x9C4) & 0xFFFF;
        // Divisions by the nonzero constants 0x271 and
        // 0x9C4, exactly as the C writes them.
        let v = dw.wrapping_sub(4).wrapping_add(t / 0x271);
        core::ptr::write_volatile(out as *mut u32, v & !0xF0000000);
        let rem = t.wrapping_sub(0x9C4u32.wrapping_mul(t / 0x9C4));
        core::ptr::write_volatile((out as *mut u8).add(4) as *mut u16, rem as u16);
        0x0FFFFFFC
    }
}
