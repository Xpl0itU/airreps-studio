//! S865 stock function at 0x08364062 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! the superseded C rewrite (see git history). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body scans five bytes for the
//! first set bit and returns its index (bit index plus
//! byte index times eight, kept to a byte), or 0xFF when
//! no bit is set — the scan the C header describes.

#![no_std]

#[no_mangle]
pub extern "C" fn first_set_bit(bytes: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut ptr = bytes;
    let mut i: u32 = 0;
    // Volatile byte reads through the caller's array: the
    // unsafe boundary, mirroring the C.
    unsafe {
        loop {
            if i == 5 {
                return 0xFF;
            }
            let c = core::ptr::read_volatile(ptr as *const u8) as u32;
            // MS-G restatement: the inner scan returns the
            // index of the lowest set bit, i.e. trailing_zeros.
            if c != 0 {
                return (c.trailing_zeros() + (i << 3)) & 0xFF;
            }
            ptr = ptr.wrapping_add(1);
            i = (i + 1) & 0xFF;
        }
    }
}
