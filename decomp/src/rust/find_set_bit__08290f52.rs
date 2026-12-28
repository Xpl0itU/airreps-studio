//! S865 stock function at 0x08290f52 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_08290f52.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body scans a0 for a set bit,
//! downward from index a1 - 1 when a2 is 0 and upward
//! from 0 otherwise, returning 1 << k for the first set
//! bit found and 0 when there is none in range.

#![no_std]

#[no_mangle]
pub extern "C" fn find_set_bit__08290f52(bits: u32, top: u32, upward: u32, _a3: u32) -> u32 {
    let n = top.wrapping_sub(1);
    // The C's shift is 1u << (k & 0xFF) compiled to an
    // ARM register LSL, whose result is 0 for shift
    // amounts of 32 and above; the guard reproduces that
    // exactly (a masked Rust shift would not).
    let bit = |k: u32| -> u32 {
        let s = k & 0xFF;
        if s >= 32 {
            0
        } else {
            1u32 << s
        }
    };
    if upward == 0 {
        let mut k = n;
        loop {
            if (k as i32) < 0 {
                return 0;
            }
            let t = bit(k);
            if t & bits != 0 {
                return t;
            }
            k = k.wrapping_sub(1);
        }
    }
    let mut k: u32 = 0;
    loop {
        if (k as i32) > (n as i32) {
            return 0;
        }
        let t = bit(k);
        if t & bits != 0 {
            return t;
        }
        k = k.wrapping_add(1);
    }
}
