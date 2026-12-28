//! S865 stock function at 0x082eb60e — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082eb60e.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_082eb394(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082eb4f2(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// ARM register-shift semantics for a byte shift amount
// (the C's `>> (sh & 0xFF)` on this target): a count of
// 32 or more yields 0 for a logical shift. Rust's `>>`
// masks the count to 5 bits instead, so the C's counts
// are reproduced explicitly here.
#[inline(always)]
fn lsr32(x: u32, sh: u32) -> u32 {
    let s = sh & 0xFF;
    if s >= 32 { 0 } else { x >> s }
}

#[no_mangle]
pub extern "C" fn fn_082eb60e(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls: the chain binds each ext_ name to the
    // stock callee.
    unsafe {
        let am1 = a2.wrapping_sub(1);
        let v = ext_082eb394(am1, a1, a2, a3);
        if (v as i32) <= 8 {
            return ext_082eb4f2(a0, a1, a1.wrapping_add(1), a2);
        }
        let sh = v.wrapping_sub(8);
        let hi = lsr32(a1, sh);
        ext_082eb4f2(a0, hi, hi.wrapping_add(1),
                     lsr32(am1, sh).wrapping_add(1))
    }
}
