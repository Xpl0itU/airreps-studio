//! S865 stock function at 0x0821480c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_0821480c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the body probes the flag bytes at
//! offsets 16, 36 and 56 of the fixed table at
//! 0x142330B8 and returns the table base plus 0x14
//! times the index (0, 1 or 2) of the first zero flag —
//! the first free slot in a 0x14-stride table — or
//! logs and returns 0 when all three are set.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn find_free_slot__0821480c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile byte probes over the fixed table: the
    // unsafe boundary.
    unsafe {
        let base: u32 = 0x142330B8;
        let bp = base as *mut u8;
        if core::ptr::read_volatile(bp.add(16)) == 0 {
            return base;
        }
        if core::ptr::read_volatile(bp.add(36)) == 0 {
            return base.wrapping_add(0x14);
        }
        let b56 = core::ptr::read_volatile(bp.add(56)) as u32;
        if b56 == 0 {
            return base.wrapping_add(0x28);
        }
        ext_08309260(0x08339484, 0x060778C8, 0, b56);
        0
    }
}
