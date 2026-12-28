//! S865 stock function at 0x082a0c48 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/082a/app_fn_082a0c48.c`.
//!
//! What it does (traced from the body): reads the gate
//! byte at record + 4 and passes it (kind 3) to the first
//! helper; scales `scaled` by the C's signed
//! (0x271 * scaled) / 1000 and passes both results to the
//! second helper with record + 0x84; returns 1 when the
//! word at record + 132 is non-zero, else 0.

#![no_std]

extern "C" {
    fn ext_082d189e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d18d0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a0c48(record: u32, scaled: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let gate = core::ptr::read_volatile(record.wrapping_add(4) as *const u8) as u32;
        let first = ext_082d189e(gate, 3, ctx2, ctx3);
        // The C's signed (0x271 * scaled) / 1000; the divisor
        // is the constant 1000, so no Rust division panic
        // path is reachable.
        let quotient = ((0x271u32.wrapping_mul(scaled) as i32) / 1000) as u32;
        ext_082d18d0(first, quotient, record.wrapping_add(0x84), 1000);
        let flag_word = core::ptr::read_volatile(record.wrapping_add(132) as *const u32);
        if flag_word != 0 {
            1
        } else {
            0
        }
    }
}
