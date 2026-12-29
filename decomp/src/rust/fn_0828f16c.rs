//! S865 stock function at 0x0828f16c — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f16c.c`. Written to the
//! Task IX idiom standard v2: the global store goes
//! through the shared JD volatile helper. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the low halfword of the first argument is stored
//! at the fixed A2DP global 0x14241904 + 8 and the
//! argument is returned unchanged), but the global's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_halfword_wide;

const A2DP_GLOBAL: u32 = 0x14241904;

#[no_mangle]
pub extern "C" fn fn_0828f16c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_halfword_wide(A2DP_GLOBAL + 8, a0);
    a0
}
