//! S865 stock function at 0x0821d744 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_0821d744.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (fetches an object through the first callee; when the
//! object's word at +4 is zero it tries a second callee
//! with tag 0x0F, and on success sets the byte at +12,
//! emits the fixed log call with code 0 and returns 0;
//! otherwise the code is 0x30 for a nonzero a0, the byte
//! is set and the log call carries the code), but what the
//! object or the codes mean is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082186b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821d744(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the fetched
    // object: the unsafe boundary (caller buffers).
    unsafe {
        let v = ext_082186b0(a0, a1, a2, a3);
        let w = core::ptr::read_volatile(v.wrapping_add(4) as *const u32);
        if w == 0 {
            let t = ext_082186b8(0x0F, w, a2, a3);
            if t == 0 {
                core::ptr::write_volatile(v.wrapping_add(12) as *mut u8, 1);
                ext_08309260(0x08339484, 0x0608098F, 1, 0);
                return 0;
            }
        }
        let code = if a0 == 0 { 0 } else { 0x30 };
        core::ptr::write_volatile(v.wrapping_add(12) as *mut u8, 1);
        ext_08309260(0x08339484, 0x0608098F, 1, code);
        code
    }
}
