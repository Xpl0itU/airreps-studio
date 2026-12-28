//! S865 stock function at 0x08214188 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/dual_lookup_hit_code__08214188.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — runs two lookups with the entry
//! arguments; a hit is the probe callee accepting (return
//! nonzero) the word at the first result's +164, or, if
//! that misses, the word at the second result's +12. The
//! code 0x0D on a hit and 0 otherwise is both logged and
//! returned.

#![no_std]

extern "C" {
    fn ext_0820f224(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082114b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08214e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn dual_lookup_hit_code__08214188(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile reads of the lookup results:
    // the unsafe boundary (caller buffers).
    unsafe {
        let v1 = ext_082114b8(a0, a1, a2, a3);
        let v2 = ext_08214e18(a0, a1, a2, a3);
        let mut hit = false;
        if v1 != 0 {
            let w = core::ptr::read_volatile(v1.wrapping_add(164) as *const u32);
            if ext_0820f224(w, a1, a2, a3) != 0 {
                hit = true;
            }
        }
        if !hit && v2 != 0 {
            let w = core::ptr::read_volatile(v2.wrapping_add(12) as *const u32);
            if ext_0820f224(w, a1, a2, a3) != 0 {
                hit = true;
            }
        }
        let code = if hit { 0x0D } else { 0 };
        ext_08309260(0x08339484, 0x0607729D, 1, code);
        code
    }
}
