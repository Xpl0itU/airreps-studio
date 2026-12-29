//! S865 stock function at 0x081cd37e — Rust port (Task
//! NV-C) of the C source of record in
//! `src/app/081c/leaf_cbz_cmp_b_cmp.c`. Written to the
//! Task IX idiom standard v2: pure value logic, no
//! memory access, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: the entry keeps its registry clean
//! name — maps 0 to 0, 3 to 1, 1 to 2, 7 to 3, and
//! anything else to 0xFF.

#![no_std]

#[no_mangle]
pub extern "C" fn leaf_cbz_cmp_b_cmp__081cd37e(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut r0 = a0;
    if r0 == 0 {
        return r0;
    }
    if r0 == 3 {
        r0 = 1;
        return r0;
    }
    if r0 == 1 {
        r0 = 2;
        return r0;
    }
    if r0 == 7 {
        r0 = 3;
    } else {
        r0 = 0xFF;
    }
    r0
}
