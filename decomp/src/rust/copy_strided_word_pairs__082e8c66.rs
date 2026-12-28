//! S865 stock function at 0x082e8c66 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/copy_strided_word_pairs.c` (entry under
//! its Task IT clean name). Written to the Task IX idiom
//! standard v2: scoped volatile helpers, the copy loop in
//! safe code. IR5's ungated transcription of this record
//! was gated as found first (exact hold, RESULTS-IR6 §2);
//! this v2 restatement is the shipped form and was gated
//! on its own run. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: full — copies count/2 word pairs (two
//! words per 8-byte step) from the strided stream at src
//! to the one at dst; the halving is the C's
//! sign-corrected shift (signed division by two, rounding
//! toward zero). Returns dst unchanged.

#![no_std]

/// One volatile word read from a caller stream — the
/// stream extents are the caller's contract, as in the C.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile word write to a caller stream.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn copy_strided_word_pairs__082e8c66(dst: u32, src: u32, count: u32, _a3: u32) -> u32 {
    // The C's halving: add the sign bit back before the
    // arithmetic shift, i.e. signed division by two
    // rounding toward zero.
    let pairs = ((count.wrapping_add(count >> 31)) as i32) >> 1;
    for i in 0..pairs {
        let off = (i as u32) << 3;
        // One strided pair per step, in the C's order:
        // low word, then the word at +4.
        unsafe {
            write_word(dst.wrapping_add(off), read_word(src.wrapping_add(off)));
            write_word(
                dst.wrapping_add(4).wrapping_add(off),
                read_word(src.wrapping_add(4).wrapping_add(off)),
            );
        }
    }
    dst
}
