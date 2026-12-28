//! S865 stock function at 0x082eb4f2 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/082e/app_fn_082eb4f2.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082eb4f2(state: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // Volatile accesses through the caller's state words:
    // the unsafe boundary, mirroring the C's access mix.
    unsafe {
        let x = core::ptr::read_volatile(state.wrapping_add(28) as *const u32);
        let q = if a3 != 0 { x / a3 } else { 0 };
        if a1 == 0 {
            core::ptr::write_volatile(
                state.wrapping_add(28) as *mut u32,
                x.wrapping_sub(q.wrapping_mul(a3.wrapping_sub(a2))),
            );
            return state;
        }
        let y = core::ptr::read_volatile(state.wrapping_add(32) as *const u32);
        core::ptr::write_volatile(
            state.wrapping_add(32) as *mut u32,
            y.wrapping_add(x)
                .wrapping_sub(q.wrapping_mul(a3.wrapping_sub(a1))),
        );
        core::ptr::write_volatile(
            state.wrapping_add(28) as *mut u32,
            q.wrapping_mul(a2.wrapping_sub(a1)),
        );
        state
    }
}
