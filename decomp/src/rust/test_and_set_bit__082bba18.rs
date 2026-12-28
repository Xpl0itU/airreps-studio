//! S865 stock function at 0x082bba18 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082bba18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence (the C header's own description): the
//! tested bit is bit (a1 - 1) & 7 of the byte at
//! a0 + ((a1 - 1) >> 3 & 0x1F) + 796; if it is set the
//! function returns 0, otherwise it sets the bit in
//! place and returns 1.

#![no_std]

#[no_mangle]
pub extern "C" fn test_and_set_bit__082bba18(base: u32, bit_no: u32, _a2: u32, _a3: u32) -> u32 {
    let d = bit_no.wrapping_sub(1);
    let idx = ((d >> 3) & 0x1F).wrapping_add(base);
    let sh = d & 0x07;
    // The volatile byte read and conditional store: the
    // unsafe boundary, mirroring the C.
    unsafe {
        let byte = core::ptr::read_volatile(idx.wrapping_add(796) as *const u8) as u32;
        // The C's sign test: ((int32_t)byte >> (sh & 0xFF))
        // << 0x1F < 0, i.e. bit sh of the byte.
        let top = (byte >> (sh & 0xFF)) << 0x1F;
        if (top as i32) < 0 {
            return 0;
        }
        core::ptr::write_volatile(
            idx.wrapping_add(796) as *mut u8,
            ((1u32 << (sh & 0xFF)) | byte) as u8,
        );
        1
    }
}
