//! S865 stock function at 0x082b17f0 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/set_global_byte_low_bits__082b17f0.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — sets the low two bits of the
//! global byte at 0x14242404 + 844: a notification call
//! runs first, the byte's low bits are replaced by 3 when
//! the flag argument is nonzero and by 1 when it is zero
//! (the rest of the byte preserved), and the masked byte
//! (low bits clear) is returned, as the C's render leaves
//! it.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global byte address.
const CELL: u32 = 0x14242404 + 844;

/// Volatile byte read at a fixed address.
#[inline(always)]
fn read_cell() -> u8 {
    unsafe { core::ptr::read_volatile(CELL as *const u8) }
}

/// Volatile byte store at a fixed address.
#[inline(always)]
fn write_cell(value: u8) {
    unsafe { core::ptr::write_volatile(CELL as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn set_global_byte_low_bits__082b17f0(
    both_bits: u32,
    _a1: u32,
    _a2: u32,
    ctx: u32,
) -> u32 {
    unsafe { ext_081fd344(0, 0x0605B02C, 0, ctx) };
    let masked = read_cell() as u32 & !3;
    let sel = if both_bits != 0 { 3 } else { 1 };
    write_cell((sel | masked) as u8);
    masked
}
