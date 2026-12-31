//! S865 stock function at 0x082eb4f2 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082e/app_fn_082eb4f2.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! control flow in safe code).
//!
//! What it does (traced from the body): fixed-point style
//! update of the two state words at state + 28 and
//! state + 32. With q = word28 / divisor (0 when the
//! divisor is 0): when sub_a is 0, word28 becomes
//! word28 - q*(divisor - sub_b); otherwise word32 becomes
//! word32 + word28 - q*(divisor - sub_a) and word28
//! becomes q*(sub_b - sub_a). Returns `state`.

#![no_std]

// The two state-word offsets.
const WORD_OFF_28: u32 = 28;
const WORD_OFF_32: u32 = 32;

/// Volatile word read at a raw address (the caller's
/// state block, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

extern "C" {
    fn ext_082eb490(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082eb4f2(state: u32, sub_a: u32, sub_b: u32, divisor: u32) -> u32 {
    let word28 = read_u32(state.wrapping_add(WORD_OFF_28));
    let quotient = if divisor != 0 { word28 / divisor } else { 0 };
    if sub_a == 0 {
        let new28 = word28.wrapping_sub(quotient.wrapping_mul(divisor.wrapping_sub(sub_b)));
        write_u32(state.wrapping_add(WORD_OFF_28), new28);
        // OC fix (NX R3 F11): stock tail-calls 0x082EB490
        // (state, sub_a, new word28, divisor) on both
        // paths; its result is the return.
        return unsafe { ext_082eb490(state, sub_a, new28, divisor) };
    }
    let word32 = read_u32(state.wrapping_add(WORD_OFF_32));
    write_u32(
        state.wrapping_add(WORD_OFF_32),
        word32
            .wrapping_add(word28)
            .wrapping_sub(quotient.wrapping_mul(divisor.wrapping_sub(sub_a))),
    );
    let new28 = quotient.wrapping_mul(sub_b.wrapping_sub(sub_a));
    write_u32(state.wrapping_add(WORD_OFF_28), new28);
    unsafe { ext_082eb490(state, sub_a, new28, divisor) }
}
