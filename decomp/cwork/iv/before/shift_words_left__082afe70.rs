//! S865 stock function at 0x082afe70 — Rust port (Task IR3)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082afe70.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

// The C keeps the render's & 0xFF count masks verbatim:
// an ARM register-count shift by 32 or more yields 0,
// which is what these helpers state.
#[inline(always)]
fn lsl_ff(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n >= 32 {
        0
    } else {
        v << n
    }
}

#[inline(always)]
fn lsr_ff(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n >= 32 {
        0
    } else {
        v >> n
    }
}

#[no_mangle]
pub extern "C" fn shift_words_left__082afe70(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the caller's word range:
    // the unsafe boundary.
    unsafe {
        let count = a1 >> 2;
        let end = a0.wrapping_add(count << 2);
        let mut carry: u32 = 0;
        let mut used: u32 = 0;
        let mut cur = a0;
        while cur != end {
            let w = core::ptr::read_volatile(cur as *const u32);
            core::ptr::write_volatile(
                cur as *mut u32,
                lsl_ff(w, a2) | carry,
            );
            used = carry;
            carry = lsr_ff(w, 0x20u32.wrapping_sub(a2));
            cur = cur.wrapping_add(4);
        }
        let rem = a1 & 3;
        if rem != 0 {
            let m = 1u32 << ((rem << 3) & 0xFF);
            let idx = ((count << 16) as i32) >> 16;
            let addr = a0.wrapping_add((idx as u32) << 2);
            let w = core::ptr::read_volatile(addr as *const u32);
            let lo = m.wrapping_sub(1);
            core::ptr::write_volatile(
                addr as *mut u32,
                (lsl_ff(w, a2) & lo) | (0u32.wrapping_sub(m) & w) | (used & lo),
            );
        }
        a0
    }
}
