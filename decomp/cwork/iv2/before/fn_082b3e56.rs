//! S865 stock function at 0x082b3e56 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/082b/app_fn_082b3e56.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b3e56(buf: u32, src_rec: u32, word_val: u32, _a3: u32) -> u32 {
    // Volatile accesses through the caller's buffer and
    // record, plus the ext_ calls: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let b = core::ptr::read_volatile(src_rec.wrapping_add(4) as *const u8) as u32;
        ext_082cf634(b, 1, 8, buf);
        let len = core::ptr::read_volatile(buf as *const u16) as u32;
        core::ptr::write_volatile(buf.wrapping_add(4) as *mut u32, word_val);
        let end = buf.wrapping_add(len);
        core::ptr::write_volatile(buf.wrapping_add(len) as *mut u8, 1);
        ext_08309de0(end.wrapping_add(1), src_rec.wrapping_add(0x51), 5, len);
        let h = core::ptr::read_volatile(src_rec.wrapping_add(102) as *const u16);
        core::ptr::write_volatile(end.wrapping_add(6) as *mut u16, h);
        buf
    }
}
