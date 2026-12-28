//! S865 stock function at 0x082e6840 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082e/app_fn_082e6840.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082e6840(src: u32, dst: u32, a2: u32, _a3: u32) -> u32 {
    // Volatile accesses through the two caller words:
    // the unsafe boundary, mirroring the C's access mix.
    unsafe {
        let w = core::ptr::read_volatile(src as *const u32);
        core::ptr::write_volatile(dst as *mut u32, w & !0x03);
        let h = core::ptr::read_volatile(src.wrapping_add(4) as *const u16) as u32;
        core::ptr::write_volatile(dst.wrapping_add(4) as *mut u16, h as u16);
        let rem = w & 0x03;
        if rem == 0 || h != 0 {
            return rem;
        }
        let mut t = (rem.wrapping_mul(0x0271)) >> 1;
        let mut ret = rem;
        if a2 == 1 {
            t = t.wrapping_add(0x0271);
            ret = 0x04E2;
            // The C's division here is signed; both
            // operands are positive on this path, and the
            // signed form is kept verbatim.
            t = t.wrapping_sub(0x04E2u32.wrapping_mul(((t as i32) / (0x04E2 as i32)) as u32));
        }
        core::ptr::write_volatile(dst.wrapping_add(4) as *mut u16, t as u16);
        ret
    }
}
