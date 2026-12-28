//! S865 stock function at 0x081ec070 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/081e/app_fn_081ec070.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a dispatch: the record fetched by the first callee
//! carries a handler word at +24; when present the
//! handler is called indirectly with itself as the fourth
//! argument, otherwise a fallback callee runs, and the
//! record's counters at +56/+60 (and +52 when the result
//! is below a2) are updated with the outcome), but what
//! the record or the handlers are is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081ebc0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ebeb8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ec070(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls, the indirect call through the record's
    // handler word, and volatile accesses to the record:
    // the unsafe boundary (caller buffers; the handler
    // address is data, exactly as in the C).
    unsafe {
        let v = ext_081ebeb8(a0 & 0xFF, a1, a2, a3);
        let v2;
        if v != 0 {
            let fp = core::ptr::read_volatile(v.wrapping_add(24) as *const u32);
            if fp != 0 {
                let handler: extern "C" fn(u32, u32, u32, u32) -> u32 =
                    core::mem::transmute(fp);
                v2 = handler(a0, a1, a2, fp);
            } else {
                v2 = ext_081ebc0c(a0, a1, a2, fp);
            }
        } else {
            v2 = ext_081ebc0c(a0, a1, a2, a3);
        }
        if v == 0 {
            return v2;
        }
        let w56 = core::ptr::read_volatile(v.wrapping_add(56) as *const u32);
        core::ptr::write_volatile(v.wrapping_add(56) as *mut u32, w56.wrapping_add(1));
        let w60 = core::ptr::read_volatile(v.wrapping_add(60) as *const u32);
        core::ptr::write_volatile(v.wrapping_add(60) as *mut u32, w60.wrapping_add(v2));
        if v2 < a2 {
            let w52 = core::ptr::read_volatile(v.wrapping_add(52) as *const u32);
            core::ptr::write_volatile(v.wrapping_add(52) as *mut u32, w52.wrapping_add(1));
        }
        v2
    }
}
