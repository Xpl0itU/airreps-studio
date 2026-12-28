//! S865 stock function at 0x0834b6d0 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/0834/app_fn_0834b6d0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0834ad7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0834b6d0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's two-word stack array, handed to the second
    // call and reloaded afterwards, exactly as in the C.
    let mut buf = [a0, a1];
    // FFI calls are the unsafe boundary.
    let w;
    unsafe {
        let v = ext_0834ad7c(a0, a1, a2, a3);
        ext_0835e814(v, buf.as_mut_ptr() as u32, a2, a3);
        w = buf[0];
    }
    let masked = a1.wrapping_sub(w) & !0xF0000000;
    if masked > 2 {
        return ((w.wrapping_sub(a1) ^ 0x08000000) >> 27) & 1;
    }
    1
}
