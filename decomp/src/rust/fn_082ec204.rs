//! S865 stock function at 0x082ec204 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082ec204.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082ec204(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // Pure arithmetic over the word at a1, as in the C:
    // the shift/subtract sequence is the absolute value,
    // the loop branches are the signed comparisons, and
    // the only memory effects are the initial load and
    // the final store back through a1 on the loop-exit
    // path.
    unsafe {
        let x = core::ptr::read_volatile(a1 as *const u32);
        if x == 0 {
            return a0;
        }
        let sgn = x >> 31;
        let asr = (x as i32) >> 31;
        let ax = x.wrapping_sub(sgn) ^ (asr as u32);
        let p = 0x7F80u32.wrapping_sub(a2).wrapping_add(0x60);
        let mut q = (0x4000u32.wrapping_sub(a3).wrapping_mul(p)) >> 15;
        let mut cnt: u32 = 1;
        let mut a2 = a2;
        while q != 0 {
            if (cnt as i32) >= (ax as i32) {
                // The C's loop-exit arm returns here,
                // before the final store.
                return a0;
            }
            let q2 = q << 1;
            q = (a3.wrapping_mul(q2)) >> 15;
            a2 = a2.wrapping_add(q2).wrapping_add(2);
            cnt = cnt.wrapping_add(1);
        }
        let mut u = (((0x8000u32.wrapping_sub(a2).wrapping_add(sgn)) as i32) >> 1) as u32;
        u = u.wrapping_sub(1);
        let w = ax.wrapping_sub(cnt);
        if (u as i32) >= (w as i32) {
            u = w;
        }
        // The C computes r4/r2 here and discards r2 with
        // no memory effect; nothing observable remains.
        let nv = cnt.wrapping_add(u).wrapping_sub(sgn);
        core::ptr::write_volatile(a1 as *mut u32, (asr as u32) ^ nv);
        a0
    }
}
