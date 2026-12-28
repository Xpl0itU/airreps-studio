//! S865 stock function at 0x0834b6d0 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/0834/app_fn_0834b6d0.c`.
//!
//! What it does (traced from the body): forwards all four
//! arguments to the first helper, then hands a two-word
//! stack pair (pair_lo, pair_hi) to the second helper,
//! which may rewrite it; the reloaded first pair word is
//! compared against pair_hi — a masked difference above 2
//! yields the extracted sign bit of the reverse
//! difference, otherwise the result is 1.

#![no_std]

extern "C" {
    fn ext_0834ad7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0834b6d0(pair_lo: u32, pair_hi: u32, ctx2: u32, ctx3: u32) -> u32 {
    // The C's two-word stack array, handed to the second
    // call and reloaded afterwards, exactly as in the C.
    let mut pair = [pair_lo, pair_hi];
    // FFI calls are the unsafe boundary.
    let reloaded;
    unsafe {
        let first = ext_0834ad7c(pair_lo, pair_hi, ctx2, ctx3);
        ext_0835e814(first, pair.as_mut_ptr() as u32, ctx2, ctx3);
        reloaded = pair[0];
    }
    let masked = pair_hi.wrapping_sub(reloaded) & !0xF0000000;
    if masked > 2 {
        return ((reloaded.wrapping_sub(pair_hi) ^ 0x08000000) >> 27) & 1;
    }
    1
}
