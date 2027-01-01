//! S865 stock function at 0x08202eb8 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_08202eb8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks,
//! control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a setup call and a log call precede a lookup keyed by
//! the low byte of the second argument: indices 0..4 read
//! a byte from the fixed table at 0x0830FDD3, larger
//! indices fall back to the fourth argument as the pointer
//! with value 0; the lookup result is returned unless it
//! is nonzero with a nonzero word at +20, in which case
//! the byte value is returned), but what the lookup or
//! the table represents is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08202d60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed byte table for indices 0..4.
const TABLE: u32 = 0x0830FDD3;
/// The word tested on the lookup result is at +20.
const WORD_OFF_20: u32 = 20;

/// Volatile byte read at a raw address (the fixed
/// table, read through the C's volatile discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_08202eb8(_unused0: u32, key_word: u32, fwd2: u32, fallback: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    unsafe { ext_0830a0c0(0, 0x14232028, fwd2, fallback) };
    let setup_result = unsafe { ext_08309260(0x08338C50, 0x0606283F, 0, fallback) };
    let idx = key_word & 0xFF;
    let (value, ptr) = if idx <= 4 {
        (read_u8(TABLE.wrapping_add(idx)), TABLE)
    } else {
        (0, fallback)
    };
    let looked_up = unsafe { ext_08202d60(setup_result, idx, 0, ptr) };
    if looked_up == 0 {
        return looked_up;
    }
    let target = read_u32(looked_up.wrapping_add(WORD_OFF_20));
    if target == 0 {
        return looked_up;
    }
    // P1-L5A: stock exits by register-indirect tail call
    // bx r3, r3 = target, with r0 = value, r1 = 0, r3 = the
    // target itself (r2 is dead post-call leftover; the last
    // architectural value was 0). One scoped block for the
    // transmuted indirect call, as in the 0x081cc874 port.
    unsafe {
        let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
            core::mem::transmute(target);
        f(value, 0, 0, target)
    }
}
