//! S865 stock function at 0x082e8c66 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/copy_strided_word_pairs__082e8c66.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — copies count/2 word pairs (two
//! words per 8-byte step) from the strided stream at src
//! to the one at dst; the halving is the C's
//! sign-corrected shift (signed division by two, rounding
//! toward zero). Returns dst unchanged.

#![no_std]

#[no_mangle]
pub extern "C" fn copy_strided_word_pairs__082e8c66(dst: u32, src: u32, count: u32, _a3: u32) -> u32 {
    // Volatile word accesses to the caller-supplied
    // streams: the unsafe boundary (extents are the
    // caller's contract, as in the C).
    unsafe {
        let t = count.wrapping_add(count >> 31);
        let n = (t as i32) >> 1;
        let mut i = 0i32;
        while i < n {
            let off = ((i as u32) << 3) as u32;
            core::ptr::write_volatile(
                dst.wrapping_add(off) as *mut u32,
                core::ptr::read_volatile(src.wrapping_add(off) as *const u32),
            );
            core::ptr::write_volatile(
                dst.wrapping_add(4).wrapping_add(off) as *mut u32,
                core::ptr::read_volatile(src.wrapping_add(4).wrapping_add(off) as *const u32),
            );
            i += 1;
        }
        dst
    }
}
