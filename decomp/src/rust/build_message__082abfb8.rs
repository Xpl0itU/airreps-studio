//! S865 stock function at 0x082abfb8 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/app_fn_082abfb8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_message__082abfb8(field_byte: u32, field_half: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let buf = ext_08309bb0(0x12, 2, a2, a3);
        if buf == 0 {
            return 0;
        }
        core::ptr::write_volatile(buf as *mut u16, 0x000Cu16);
        core::ptr::write_volatile(buf.wrapping_add(12) as *mut u8, 0x08u8);
        core::ptr::write_volatile(buf.wrapping_add(13) as *mut u8, 0x04u8);
        core::ptr::write_volatile(buf.wrapping_add(14) as *mut u8, field_byte as u8);
        // Offset 15 is odd: the halfword store is
        // unaligned-capable, as in the C.
        core::ptr::write_unaligned(buf.wrapping_add(15) as *mut u16, field_half as u16);
        core::ptr::write_volatile(buf.wrapping_add(17) as *mut u8, a2 as u8);
        buf
    }
}
