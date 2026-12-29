//! S865 stock function at 0x081cc0c6 — Rust port (Task NV-A) of the
//! C source of record `src/app/081c/struct_init_fields_app.c`: store the
//! byte 1 at offsets 0x51 and 0x50 of the object in the first argument,
//! and return the object pointer. Accesses go through the shared JD
//! volatile helpers. Proof is the fw-opt adjudication through
//! fw_opt_driver_rs.py (see RESULTS-NVA / adjudication-nva.json).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte_wide;

#[no_mangle]
pub extern "C" fn struct_init_fields_app__081cc0c6(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_byte_wide(a0.wrapping_add(0x51), 1);
    write_byte_wide(a0.wrapping_add(0x50), 1);
    a0
}
