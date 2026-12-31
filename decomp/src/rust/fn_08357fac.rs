//! S865 stock function at 0x08357fac — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ
//! readability rewrite in `src/app/0835/app_fn_08357fac.c`.
//!
//! What it does (traced from the body): an in-place update
//! over the state object (third argument, returned). It
//! reads the word at state + 128 and the inner pointer at
//! state + 16, and forms their product with the factor.
//! A side value is computed from the params halfwords at
//! +8 and +6 and the product (a guarded division by the +8
//! halfword) and then discarded, exactly as the C computes
//! and discards it — its volatile reads stay. The word at
//! state + 56 is rewritten as (word − product*4) with the
//! top nibble cleared. The halfword at inner + 10 is
//! reduced by the factor. If the low bit of the byte at
//! inner + 7 is set, the word at state + 56 gains the
//! params halfword at +6 times 4 (top nibble cleared
//! again); otherwise a callee runs with the unaligned word
//! at params + 1 (a genuine unaligned access on a
//! non-buffer object, kept per the v2 standard). A log
//! callee receives the state's first byte, the params
//! halfword at +8 is stored at state + 128, and the state
//! pointer is returned. The fourth argument is unused.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0835e6c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08363d10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn read_unaligned_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_unaligned(addr as *const u32) }
}

#[inline(always)]
fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_08357fac(params: u32, factor: u32, state: u32, _unused3: u32) -> u32 {
    let word128 = read_word(state.wrapping_add(128));
    let inner = read_word(state.wrapping_add(16));
    let product = word128.wrapping_mul(factor);
    // The side computation, kept with its volatile
    // reads: OC fix (NX R3 F16) — stock carries this
    // value (r5) into the exit tail call, it is not
    // discarded.
    let r5v: u32 = if factor == 0 {
        factor
    } else {
        let half8 = read_halfword(params.wrapping_add(8));
        let half6 = read_halfword(params.wrapping_add(6));
        let t = half8.wrapping_sub(1).wrapping_sub(half6).wrapping_add(product);
        (if half8 != 0 { t / half8 } else { 0 }) & 0xFFFF
    };
    let word56 = read_word(state.wrapping_add(56));
    write_word(
        state.wrapping_add(56),
        word56.wrapping_sub(product << 2) & !0xF0000000,
    );
    let half10 = read_halfword(inner.wrapping_add(10));
    write_halfword(inner.wrapping_add(10), half10.wrapping_sub(factor) as u16);
    let gate = read_byte(inner.wrapping_add(7));
    if gate & 1 != 0 {
        let half6 = read_halfword(params.wrapping_add(6));
        let word56 = read_word(state.wrapping_add(56));
        write_word(
            state.wrapping_add(56),
            word56.wrapping_add(half6 << 2) & !0xF0000000,
        );
    } else {
        let word1 = read_unaligned_word(params.wrapping_add(1));
        // OC fix (NX R3 F25): stock's 4th argument is
        // gate << 31, exactly 0 on this gate-clear path.
        unsafe { ext_0835e6c4(word1, state.wrapping_add(0x38), state.wrapping_add(0x38), 0) };
    }
    let byte0 = read_byte(state);
    unsafe { ext_08366168(1, 0x060CD8A2, 1, byte0) };
    let half8 = read_halfword(params.wrapping_add(8));
    write_word(state.wrapping_add(128), half8);
    // OC fix (NX R3 F16): the converged exit tail-calls
    // 0x08363D10(state, r5v, log_call_r2, half8); r2 at
    // the tail is the log callee's leftover, carried
    // here as its pre-call value 1. The tail callee's
    // result is the return.
    unsafe { ext_08363d10(state, r5v, 1, half8) }
}
