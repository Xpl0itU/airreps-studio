//! S865 stock function at 0x081cc090 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record). Original: the readability
//! rewrite in `src/app/081c/app_fn_081cc090.c`.
//!
//! What it does (traced from the body): for a value in
//! 0..=5, stores its two low fields as bytes through the
//! caller's pointer — bit 0 at +0, the remaining bits at
//! +1 — and returns the value unchanged. Larger values are
//! returned with no store. Arguments 2..3 are unused.

#![no_std]

#[no_mangle]
pub extern "C" fn store_value_split_bytes__081cc090(
    value: u32,
    dest: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    if value > 5 {
        return value;
    }
    // Volatile byte stores through the caller's pointer:
    // the unsafe boundary, as in the C.
    unsafe {
        core::ptr::write_volatile(dest as *mut u8, (value & 1) as u8);
        core::ptr::write_volatile(dest.wrapping_add(1) as *mut u8, (value >> 1) as u8);
    }
    value
}
