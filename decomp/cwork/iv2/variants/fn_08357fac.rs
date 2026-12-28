//! S865 stock function at 0x08357fac — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ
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
//! at params + 1. A log callee receives the state's first
//! byte, the params halfword at +8 is stored at
//! state + 128, and the state pointer is returned. The
//! fourth argument is unused. The word read at params + 1
//! is unaligned in the C and uses the unaligned helper.

#![no_std]

extern "C" {
    fn ext_0835e6c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08357fac(params: u32, factor: u32, state: u32, _unused3: u32) -> u32 {
    // Volatile reads of the state's word at +128 and inner
    // pointer at +16: the unsafe boundary, as in the C.
    let (word128, inner) = unsafe {
        (
            core::ptr::read_volatile(state.wrapping_add(128) as *const u32),
            core::ptr::read_volatile(state.wrapping_add(16) as *const u32),
        )
    };
    let product = word128.wrapping_mul(factor);
    // The discarded side computation, kept with its
    // volatile reads (the C computes it on both arms and
    // discards it): the unsafe boundary.
    let _discarded: u32 = if factor == 0 {
        factor
    } else {
        unsafe {
            let half8 = core::ptr::read_volatile(params.wrapping_add(8) as *const u16) as u32;
            let half6 = core::ptr::read_volatile(params.wrapping_add(6) as *const u16) as u32;
            let t = half8.wrapping_sub(1).wrapping_sub(half6).wrapping_add(product);
            (if half8 != 0 { t / half8 } else { 0 }) & 0xFFFF
        }
    };
    // Volatile read-modify-write of the state word at +56:
    // the unsafe boundary.
    unsafe {
        let word56 = core::ptr::read_volatile(state.wrapping_add(56) as *const u32);
        core::ptr::write_volatile(
            state.wrapping_add(56) as *mut u32,
            word56.wrapping_sub(product << 2) & !0xF0000000,
        );
    }
    // Volatile read of the gate byte at inner + 7 and the
    // halfword reduction at inner + 10: the unsafe
    // boundary.
    let gate = unsafe {
        let half10 = core::ptr::read_volatile(inner.wrapping_add(10) as *const u16) as u32;
        let reduced = half10.wrapping_sub(factor);
        core::ptr::write_volatile(inner.wrapping_add(10) as *mut u16, reduced as u16);
        core::ptr::read_volatile(inner.wrapping_add(7) as *const u8) as u32
    };
    if gate & 1 != 0 {
        // Volatile gain pass over the state word at +56:
        // the unsafe boundary.
        unsafe {
            let half6 = core::ptr::read_volatile(params.wrapping_add(6) as *const u16) as u32;
            let word56 = core::ptr::read_volatile(state.wrapping_add(56) as *const u32);
            core::ptr::write_volatile(
                state.wrapping_add(56) as *mut u32,
                word56.wrapping_add(half6 << 2) & !0xF0000000,
            );
        }
    } else {
        // Unaligned volatile word read and the callee: the
        // unsafe boundary. The chain binds each ext_ name to
        // the stock callee.
        unsafe {
            let word1 = core::ptr::read_unaligned(params.wrapping_add(1) as *const u32);
            ext_0835e6c4(word1, state.wrapping_add(0x38), state.wrapping_add(0x38), gate);
        }
    }
    // Volatile read of the state's first byte, the log
    // call, and the final halfword store: the unsafe
    // boundary.
    unsafe {
        let byte0 = core::ptr::read_volatile(state as *const u8) as u32;
        ext_08366168(1, 0x060CD8A2, 1, byte0);
        let half8 = core::ptr::read_volatile(params.wrapping_add(8) as *const u16) as u32;
        core::ptr::write_volatile(state.wrapping_add(128) as *mut u32, half8);
    }
    state
}
