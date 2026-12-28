//! S865 stock function at 0x0829b89c — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_0829b89c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_message__0829b89c(src: u32, field_word: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let buf = ext_0829b5b2(0xFF, 0, 8, ctx);
        if buf == 0 {
            return 0;
        }
        let h = core::ptr::read_volatile(buf as *const u16) as u32;
        let q = buf.wrapping_add(h);
        core::ptr::write_volatile(q as *mut u8, 6u8);
        let b0 = core::ptr::read_volatile(src as *const u8) as u32;
        core::ptr::write_volatile(q.wrapping_add(1) as *mut u8, b0 as u8);
        let b2 = core::ptr::read_volatile(src.wrapping_add(2) as *const u8) as u32;
        // `q` derives from the header length, so the
        // halfword/word stores are unaligned-capable,
        // as in the C.
        core::ptr::write_unaligned(q.wrapping_add(2) as *mut u16, b2 as u16);
        core::ptr::write_unaligned(q.wrapping_add(4) as *mut u32, field_word);
        ext_082d11a0(buf, 0, q, b2);
        1
    }
}
