//! S865 stock function at 0x081cb184 — Rust port (Task NV-A) of the
//! C source of record `src/app/081c/scan_loop_app_2.c`: strlen — count
//! bytes from the first argument until the first zero byte. Accesses go
//! through the shared JD volatile helpers. Proof is the fw-opt
//! adjudication through fw_opt_driver_rs.py (see RESULTS-NVA /
//! adjudication-nva.json).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

#[no_mangle]
pub extern "C" fn scan_loop_app_2__081cb184(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut n: u32 = 0;
    while read_byte(a0.wrapping_add(n)) != 0 {
        n += 1;
    }
    n
}
