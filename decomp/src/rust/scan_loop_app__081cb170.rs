//! S865 stock function at 0x081cb170 — Rust port (Task NV-A) of the
//! C source of record `src/app/081c/scan_loop_app.c`: a strcmp-style scan —
//! walk both byte strings while the first string's byte is nonzero and
//! equal to the second's, then return the byte difference. Accesses go
//! through the shared JD volatile helpers. Proof is the fw-opt
//! adjudication through fw_opt_driver_rs.py (see RESULTS-NVA /
//! adjudication-nva.json).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

#[no_mangle]
pub extern "C" fn scan_loop_app__081cb170(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut p = a0;
    let mut q = a1;
    loop {
        let b = read_byte(p);
        p += 1;
        let c = read_byte(q);
        q += 1;
        if b >= 1 && b == c {
            continue;
        }
        return b.wrapping_sub(c);
    }
}
