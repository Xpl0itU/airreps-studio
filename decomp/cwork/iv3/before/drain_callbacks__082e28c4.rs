//! S865 stock function at 0x082e28c4 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/app_fn_082e28c4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — drains up to
//! three stored handler pointers at the first
//! argument's +296/+300/+304: each nonzero pointer
//! is invoked through the dispatch callee (the first
//! with the entry arguments, the others with a zero
//! fourth argument) and its slot is cleared. Returns
//! the third invocation's result, or zero when the
//! third slot was empty.

#![no_std]

extern "C" {
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn drain_callbacks__082e28c4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // caller's slot struct: the unsafe boundary (a
    // raw address of unprovable extent).
    unsafe {
        let obj = a0 as *mut u8;
        for (i, off) in [296usize, 300, 304].iter().enumerate() {
            let slot = obj.add(*off) as *mut u32;
            let handler = core::ptr::read_volatile(slot);
            if handler == 0 {
                if i == 2 {
                    return 0;
                }
                continue;
            }
            let result = ext_08309150(handler, a1, a2, if i == 0 { a3 } else { 0 });
            core::ptr::write_volatile(slot, 0);
            if i == 2 {
                return result;
            }
        }
        0
    }
}
