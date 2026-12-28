//! S865 stock function at 0x081ecfe8 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081ecfe8.c`, restated to the
//! Task IX idiom standard v2: the null-counter case is an
//! `Option`-returning helper consumed with let-else, and
//! the decrement step is a named constant. Behaviour
//! transcribed statement by statement from the shipped
//! port; proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_0823ac40(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const DECREMENT_STEP: u32 = 0x1000;

/// The counter address as a word pointer, or None when
/// the caller passed the null address.
fn counter_word(ptr: u32) -> Option<*mut u32> {
    if ptr == 0 {
        None
    } else {
        Some(ptr as *mut u32)
    }
}

#[no_mangle]
pub extern "C" fn checked_decrement_word__081ecfe8(fwd0: u32, fwd1: u32, counter_ptr: u32, flag_arg: u32) -> u32 {
    let Some(p) = counter_word(counter_ptr) else {
        return 3;
    };
    if fwd0 == 0 || fwd1 == 0 {
        return 3;
    }
    if flag_arg != 0 {
        return 2;
    }
    // FFI call: the chain binds ext_0823ac40 to the stock
    // callee; the call itself is the unsafe boundary.
    let ret = unsafe { ext_0823ac40(fwd0, fwd1, counter_ptr, flag_arg) };
    if ret != 0 {
        return 1;
    }
    // Volatile word access through the caller-supplied
    // address, exactly as the C performs it.
    unsafe {
        let w = core::ptr::read_volatile(p);
        core::ptr::write_volatile(p, w.wrapping_sub(DECREMENT_STEP));
    }
    0
}
