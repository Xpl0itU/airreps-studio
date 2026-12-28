//! S865 stock function at 0x082eb4f2 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082e/app_fn_082eb4f2.c`.
//!
//! What it does (traced from the body): fixed-point style
//! update of the two state words at state + 28 and
//! state + 32. With q = word28 / divisor (0 when the
//! divisor is 0): when sub_a is 0, word28 becomes
//! word28 - q*(divisor - sub_b); otherwise word32 becomes
//! word32 + word28 - q*(divisor - sub_a) and word28
//! becomes q*(sub_b - sub_a). Returns `state`.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082eb4f2(state: u32, sub_a: u32, sub_b: u32, divisor: u32) -> u32 {
    // Volatile accesses through the caller's state words:
    // the unsafe boundary, mirroring the C's access mix.
    unsafe {
        let word28 = core::ptr::read_volatile(state.wrapping_add(28) as *const u32);
        let quotient = if divisor != 0 { word28 / divisor } else { 0 };
        if sub_a == 0 {
            core::ptr::write_volatile(
                state.wrapping_add(28) as *mut u32,
                word28.wrapping_sub(quotient.wrapping_mul(divisor.wrapping_sub(sub_b))),
            );
            return state;
        }
        let word32 = core::ptr::read_volatile(state.wrapping_add(32) as *const u32);
        core::ptr::write_volatile(
            state.wrapping_add(32) as *mut u32,
            word32.wrapping_add(word28)
                .wrapping_sub(quotient.wrapping_mul(divisor.wrapping_sub(sub_a))),
        );
        core::ptr::write_volatile(
            state.wrapping_add(28) as *mut u32,
            quotient.wrapping_mul(sub_b.wrapping_sub(sub_a)),
        );
        state
    }
}
