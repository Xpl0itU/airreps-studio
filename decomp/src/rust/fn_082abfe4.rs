//! S865 stock function at 0x082abfe4 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082abfe4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082abfe4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI call and volatile accesses over the
    // callee-supplied block: the unsafe boundary.
    unsafe {
        let v = ext_08309bb0(0x11, 2, a2, a3);
        if v == 0 {
            return v;
        }
        let vb = v as *mut u8;
        core::ptr::write_volatile(vb as *mut u16, 0x0C);
        core::ptr::write_volatile(vb.add(12), 9);
        core::ptr::write_volatile(vb.add(13), 3);
        core::ptr::write_volatile(vb.add(14), a0 as u8);
        core::ptr::write_volatile(vb.add(15) as *mut u16, a1 as u16);
        v
    }
}
